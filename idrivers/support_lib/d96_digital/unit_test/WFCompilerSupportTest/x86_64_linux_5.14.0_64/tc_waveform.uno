Unison:SyntaxRevision6.310000;
__AliasMap WFCompilerAliasMap {
    __Group {
        __NumData = 1;
        __Alias 0 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias 1 {  __Data = 1;  __Direction = Input;  __Source = Pat; }
     }
    __Group {
        __NumData = 1;
        __Alias L {  __Data = 0;  __Direction = Output;  __Source = Pat; }
        __Alias H {  __Data = 1;  __Direction = Output;  __Source = Pat; }
        __Alias x {  __Data = -1; __Direction = Mask;  __Source = Pat; }
        __Alias X {  __Data = -1; __Direction = Mask;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias s {  __Data = 0;  __Direction = Both;  __Source = Pat; }
        __Alias S {  __Data = 1;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias n {  __Data = 0;  __Direction = Both;  __Source = Pat; }
        __Alias N {  __Data = 1;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias z {  __Data = 0;  __Direction = Both;  __Source = Pat; }
        __Alias Z {  __Data = 1;  __Direction = Both;  __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias o {  __Data = 0;  __Direction = Both;  __Source = Pat; }
        __Alias O {  __Data = 1;  __Direction = Both;  __Source = Pat; }
    }
}

__AliasMap WFCompilerAliasMap2 {
    __Group {
        __NumData = 1;
        __Alias 0 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias 1 {  __Data = 1;  __Direction = Input;  __Source = Pat; }
        __Alias L {  __Data = 0;  __Direction = Output;  __Source = Pat; }
        __Alias H {  __Data = 1;  __Direction = Output;  __Source = Pat; }
        __Alias x {  __Data = -1; __Direction = Mask;  __Source = Pat; }
        __Alias X {  __Data = -1; __Direction = Mask;  __Source = Pat; }
    }
    __Group { /* For the compliment formats */
        __NumData = 1;
        __Alias k {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias K {  __Data = 1;  __Direction = Input;  __Source = Pat; }
    }
    __Group { /* For the window format */
        __NumData = 1;
        __Alias w {  __Data = 0;  __Direction = Output;  __Source = Pat; }
        __Alias W {  __Data = 1;  __Direction = Output;  __Source = Pat; }
    }
    __Group { /* For the float/valid format */
        __NumData = 1;
        __Alias p {  __Data = 256;  __Direction = Output;  __Source = Pat; } /* D-CF */
        __Alias q {  __Data = 257;  __Direction = Output;  __Source = Pat; } /* D-CV */
    }
    __Group { /* For float/valid (2 edges) formats */
        __NumData = 2;
        __Alias r { __Data = 768; __Direction = Output; __Source = Pat; } /* D-CF D2-CF */
        __Alias s { __Data = 771; __Direction = Output; __Source = Pat; } /* D-CV D2-CV */
    }
    __Group { /* For Nrz2, Rz2, Ro2, Rc2, Pbc2 formats */
        __NumData = 2;
        __Alias 2 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = 2; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = 3; __Direction = Input; __Source = Pat; }
    }
    __Group { /* For Edge2 and Window2 formats */
        __NumData = 2;
        __Alias 6 { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = 2; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = 3; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 0;
        __Alias M {  __Data = -1;  __Direction = Mask;    __Source = Pat; } /* For Mask formats */
    }
    __Group {
        __NumData = 0;
        __Alias P {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* EdgeFloat */
    }
    __Group {
        __NumData = 0;
        __Alias Q {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* EdgeValid */
    }
    __Group {
        __NumData = 0;
        __Alias R {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* EdgeLow */
    }
    __Group {
        __NumData = 0;
        __Alias S {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* EdgeHigh */
    }
    __Group { /* For Nrz3 format */
        __NumData = 3;
        __Alias a {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias b {  __Data = 1;  __Direction = Input;  __Source = Pat; }
        __Alias c {  __Data = 2;  __Direction = Input;  __Source = Pat; }
        __Alias d {  __Data = 3;  __Direction = Input;  __Source = Pat; }
        __Alias e {  __Data = 4;  __Direction = Input;  __Source = Pat; }
        __Alias f {  __Data = 5;  __Direction = Input;  __Source = Pat; }
        __Alias g {  __Data = 6;  __Direction = Input;  __Source = Pat; }
        __Alias h {  __Data = 7;  __Direction = Input;  __Source = Pat; }
    }
    __Group { /* For Searching formats */
        __NumData = 1;
        __Alias z { __Data = 0; __Direction = Output; __Source = Pat; }
    }
    __Group { /* For Searching formats */
        __NumData = 1;
        __Alias o { __Data = 1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 0;
        __Alias t {  __Data = -1;  __Direction = Input;  __Source = Pat; } /* CLK */
    }
    __Group {
        __NumData = 0;
        __Alias T{  __Data = -1;  __Direction = Input;  __Source = Pat; } /* CLKC */
    }
    __Group {
        __NumData = 0;
        __Alias u {  __Data = -1;  __Direction = Input;  __Source = Pat; } /* CLK2 */
    }
    __Group {
        __NumData = 0;
        __Alias U{  __Data = -1;  __Direction = Input;  __Source = Pat; } /* CLK2C */
    }
    __Group {
        __NumData = 0;
        __Alias Z {  __Data = -1;  __Direction = Input;  __Source = Pat; } /* LOW */
    }
    __Group {
        __NumData = 0;
        __Alias O {  __Data = -1;  __Direction = Input;  __Source = Pat; } /* HIGH */
    }
    __Group {
        __NumData = 0;
        __Alias F {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* WindowFloat */
    }
    __Group {
        __NumData = 0;
        __Alias A {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* WindowLow */
    }
    __Group {
        __NumData = 0;
        __Alias B {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* WindowHigh */
    }
    __Group {
        __NumData = 0;
        __Alias C {  __Data = -1;  __Direction = Output;  __Source = Pat; } /* WindowValid */
    }
}
__FormatSet FormatSet_1 {
    __Format Off {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Off }
        __IOVariation IONone     { __DriveOff, }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOff }
        __IOVariation IOOutput   { __DriveOff, }
    }
    __Format RZ { 
        __Type = Drive; 
        __NumData = 1; 
        __EventNames { Entry, On, Data, Return, Off } 
        __IOVariation IONone { __DriveOn, , __DriveData, __DriveLow, } 
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow, } 
        __IOVariation IOInput { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow, __DriveOff } 
        __IOVariation IOOutput { __DriveOn, , __DriveData, __DriveLow, } 
    }
    __Format RO { 
        __Type = Drive; 
        __NumData = 1; 
        __EventNames { Entry, On, Data, Return, Off } 
        __IOVariation IONone { __DriveOn, , __DriveData, __DriveHigh, } 
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh, } 
        __IOVariation IOInput { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh, __DriveOff } 
        __IOVariation IOOutput { __DriveOn, , __DriveData, __DriveHigh, } 
    }
    __Format SBC { 
        __Type = Drive; 
        __NumData = 1; 
        __EventNames { Entry, Precede, Data, Return, Off } 
        __IOVariation IONone { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot, } 
        __IOVariation IOBidirect { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot, } 
        __IOVariation IOInput { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot, __DriveOff } 
        __IOVariation IOOutput { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot, } 
    }
    __Format NRZ { 
        __Type = Drive; 
        __NumData = 1; 
        __EventNames { Entry, On, Data, Off } 
        __IOVariation IONone { __DriveOn, , __DriveData, } 
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, } 
        __IOVariation IOInput { __UnknownPrevious, __DriveOn, __DriveData, __DriveOff } 
        __IOVariation IOOutput { __DriveOn, , __DriveData, } 
    }
    __Format Edge { 
        __Type = Compare; 
        __NumData = 1; 
        __EventNames { Entry, Off, Data, On } 
        __IOVariation IONone { __DriveOff, , __CompareData, } 
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareData, } 
        __IOVariation IOInput { __DriveOff, , __CompareData, } 
        __IOVariation IOOutput { __UnknownPrevious, __DriveOff, __CompareData, __DriveOn } 
    }
}
__WaveformTable WaveformAll {
    __FormatSet FormatSet_1;
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row0 {
        __Alias = x, X;  /* What insures that this is valid?? */
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;  /* What insures that this is valid?? */
        __Drive Off  {  /* What insures that this is valid?? */
            __Expression { __String = "anrz_on"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "zt5"; __Type = s; }
        }
    }
    __Row Row1 {
        __Alias = z, Z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RZ {
            __Expression { __String = "anrz_on"; __Type = s; },  /* Drive On */
            __Expression { __String = "zt1"; __Type = s; },      /* Drive Data */
            __Expression { __String = "zt2"; __Type = s; }       /* Drive Low */
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "zt5"; __Type = s; }
        }
    }
    __Row Row2 {
        __Alias = o, O;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO {
            __Expression { __String = "anrz_on"; __Type = s; },  /* Drive On */
            __Expression { __String = "ot1"; __Type = s; },      /* Drive Data */
            __Expression { __String = "ot2"; __Type = s; }       /* Drive High */
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "ot5"; __Type = s; }
        }
    }
    __Row Row3 {
        __Alias = s, S;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBC {
            __Expression { __String = "st3"; __Type = s; },
            __Expression { __String = "st1"; __Type = s; },
            __Expression { __String = "st2"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "st5"; __Type = s; }
        }
    }
    __Row Row4 {
        __Alias = n, N;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "nt1"; __Type = s; },
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "nt5"; __Type = s; }
        }
    }
    __Row Row5 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "nt1"; __Type = s; },
        }
        __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "zt5"; __Type = s; }
        }
    }
}
__WaveformTable WaveformTable2 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row Row0 {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "mt1"; __Type = s; }
        }
         __Compare Edge {
            __Expression { __String = "anrz_on"; __Type = s; },
            __Expression { __String = "zt5"; __Type = s; }
        }
    }
}
__WaveformTable WFT_NrzNrzc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
    __Row RowNrzc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
    }
    __Row RowDrvLow {
        __Alias = Z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive Low {
            __Expression { __String = "std_t10"; __Type = s; }     /* 10% of cycle */
        }
    }
    __Row RowDrvHigh {
        __Alias = O;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive High {
            __Expression { __String = "std_t10"; __Type = s; }     /* 10% of cycle */
        }
    }
    __Row RowNrzCompareLow {
        __Alias = R;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare EdgeLow {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowNrzCompareHigh {
        __Alias = S;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare EdgeHigh {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowNrzSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrzl_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowNrzSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrzh_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowNrzCompareFloat {
        __Alias = P;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare EdgeFloat {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowNrzCompareValid {
        __Alias = Q;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare EdgeValid {
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowNrzFloatValidData {
        __Alias = p, q;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "std_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
}
__WaveformTable WFT_RzRzc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRzc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRzSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rzl_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowRzSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rzh_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
}
__WaveformTable WFT_RoRoc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRo {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "ro_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRoc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive ROC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "ro_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRoSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rol_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowRoSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "roh_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
}
__WaveformTable WFT_RcRcc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRc {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rc_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRcc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RCC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rc_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRcSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rcl_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowRcSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rch_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
}
__WaveformTable WFT_ManManc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowMan {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive MAN {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowManc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive MANC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }     /* 70% of cycle */
        }
    }
    __Row RowManSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "manl_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
    __Row RowManSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "manh_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
}
__WaveformTable WFT_PbcPbcc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowPbc {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPbcc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBCC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPbcSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbcl_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
    __Row RowPbcSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbch_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
}
__WaveformTable WFT_PboPboc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowPbo {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBO {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPboc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBOC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPboSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbol_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
    __Row RowPboSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pboh_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
}
__WaveformTable WFT_PbzPbzc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowPbz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPbzc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBZC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle - Comp edge is first */
        }
    }
    __Row RowPbzSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbzl_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
    __Row RowPbzSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbzh_t70"; __Type = s; }    /* 70% of cycle */
        }
    }
}
__WaveformTable WFT_SbcSbcc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowSbc {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBC {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSbcc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllIns+AllBids"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBCC {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSbcW {
        __Alias = w, W;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window {
            __Expression { __String = "std_t40"; __Type = s; },    /* 40% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }     /* 60% of cycle */
        }
    }
    __Row RowSbcSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sbcl_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
    __Row RowSbcSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sbch_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
}
__WaveformTable WFT_SboSboc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowSbo {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBO {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSboc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllIns+AllBids"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBOC {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSboW {
        __Alias = w, W;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window {
            __Expression { __String = "std_t40"; __Type = s; },    /* 40% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }     /* 60% of cycle */
        }
    }
    __Row RowSboSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sbol_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
    __Row RowSboSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sboh_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
}
__WaveformTable WFT_SbzSbzc_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowSbo {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBZ {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSbzc {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllIns+AllBids"; __Type = PIN; }
        __IOType = IONone;
        __Drive SBZC {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t40"; __Type = s; }      /* 40% of cycle - Comp edge is first */
        }
    }
    __Row RowSbzW {
        __Alias = w, W;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window {
            __Expression { __String = "std_t40"; __Type = s; },    /* 40% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }     /* 60% of cycle */
        }
    }
    __Row RowSbzSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sbzl_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
    __Row RowSbzSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "sbzh_t40"; __Type = s; }    /* 40% of cycle */
        }
    }
}
__WaveformTable WFT_Nrz2_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
            __Expression { __String = "std_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowNrz2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ2 {
//            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Mask {
        }
    }
    __Row RowNrz2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
//            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
    __Row RowNrz2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
    __Row RowNrz2SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz2l_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowNrz2SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz2h_t30"; __Type = s; }     /* 30% of cycle */
        }
    }
    __Row RowNrz2FloatValidData2 {
        __Alias = r, s;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
}
__WaveformTable WFT_Rz2_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRz2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RZ2 {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t50"; __Type = s; },     /* 50% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
    __Row RowRz2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
            __Expression { __String = "std_t20"; __Type = s; },     /* 20% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }      /* 60% of cycle */
        }
    }
    __Row RowRz2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
    __Row RowRz2SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rz2l_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
    __Row RowRz2SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rz2h_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
}
__WaveformTable WFT_Ro2_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRo {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RO {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRo2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RO2 {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t50"; __Type = s; },     /* 50% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
    __Row RowRo2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
            __Expression { __String = "std_t20"; __Type = s; },     /* 20% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }      /* 60% of cycle */
        }
    }
    __Row RowRo2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
    __Row RowRo2SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "ro2l_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
    __Row RowRo2SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "ro2h_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
}
__WaveformTable WFT_Rc2_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRc {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rc_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRc2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RC2 {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t50"; __Type = s; },     /* 50% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
    __Row RowRc2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
            __Expression { __String = "std_t20"; __Type = s; },     /* 20% of cycle */
            __Expression { __String = "std_t60"; __Type = s; }      /* 60% of cycle */
        }
    }
    __Row RowRc2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
    __Row RowRc2SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rc2l_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
    __Row RowRc2SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "rc2h_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
}
__WaveformTable WFT_Pbc2_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowPbc {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive PBC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "pbc_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowPbc2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive PBC2 {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t50"; __Type = s; },     /* 50% of cycle */
            __Expression { __String = "std_t70"; __Type = s; }      /* 70% of cycle */
        }
    }
    __Row RowPbc2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge2 {
            __Expression { __String = "std_t40"; __Type = s; },     /* 40% of cycle */
            __Expression { __String = "std_t80"; __Type = s; }      /* 80% of cycle */
        }
    }
    __Row RowPbc2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
    __Row RowPbc2SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbc2l_t40"; __Type = s; }     /* 40% of cycle */
        }
    }
    __Row RowPbc2SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "pbc2h_t40"; __Type = s; }     /* 40% of cycle */
        }
    }
}
__WaveformTable WFT_Nrz3_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowNrz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
//            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; }      /* 10% of cycle */
        }
        __Compare Edge {
//            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "nrz_t30"; __Type = s; }      /* 30% of cycle */
        }
    }
    __Row RowNrz3 {
        __Alias = a, b, c, d, e, f, g, h;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ3 {
//            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t30"; __Type = s; },
            __Expression { __String = "std_t50"; __Type = s; }
        }
    }
    __Row RowNrz3SearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz3l_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
    __Row RowNrz3SearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "nrz3h_t20"; __Type = s; }     /* 20% of cycle */
        }
    }
}

__WaveformTable WFT_Clks_IoN {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
            __Expression { __String = "std_t20"; __Type = s; }      /* 20% of cycle */
        }
    }
    __Row RowClk {
        __Alias = t;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive CLK {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t50"; __Type = s; }
        }
    }
    __Row RowClkC {
        __Alias = T;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive CLKC {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t50"; __Type = s; }
        }
    }
    __Row RowClk2 {
        __Alias = u;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive CLK2 {
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t30"; __Type = s; },
            __Expression { __String = "std_t50"; __Type = s; },
            __Expression { __String = "std_t70"; __Type = s; }
        }
    }
    __Row RowClk2C {
        __Alias = U;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IONone;
        __Drive CLK2C {
            __Expression { __String = "std_t10"; __Type = s; },
            __Expression { __String = "std_t30"; __Type = s; },
            __Expression { __String = "std_t50"; __Type = s; },
            __Expression { __String = "std_t70"; __Type = s; }
        }
    }
    __Row RowClkSearchLow {
        __Alias = z;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "clkl_t20"; __Type = s; }    /* 20% of cycle */
        }
    }
    __Row RowClkSearchHigh {
        __Alias = o;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "clkh_t20"; __Type = s; }    /* 20% of cycle */
        }
    }
}
__WaveformTable WFT_Rz2Window2 {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "std_per*10"; __Type = ANY_REAL; }
    __Row RowRz {
        __Alias = 0, 1, L, H, x, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowRz2 {
        __Alias = 2, 3, 4, 5;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Drive RZ2 {
            __Expression { __String = "std_t00"; __Type = s; },     /* 0% of cycle */
            __Expression { __String = "std_t40"; __Type = s; },     /* 40% of cycle */
            __Expression { __String = "std_t50"; __Type = s; },     /* 50% of cycle */
            __Expression { __String = "std_t90"; __Type = s; }      /* 90% of cycle */
        }
    }
    __Row RowRz2Edge2 {
        __Alias = 6, 7, 8, 9;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Window2 {
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
            __Expression { __String = "std_t60"; __Type = s; },     /* 60% of cycle */
            __Expression { __String = "std_t80"; __Type = s; }      /* 80% of cycle */
        }
    }
    __Row RowRz2Mask {
        __Alias = M;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Mask {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
        }
    }
}
__WaveformTable WFT_WindowFloatValid {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
            __Expression { __String = "std_t20"; __Type = s; }      /* 20% of cycle */
        }
    }
    __Row RowRz {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowCompareFloat {
        __Alias = P;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare EdgeFloat {
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowWF {
        __Alias = F;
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
    __Row RowCompareValid {
        __Alias = Q;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare EdgeValid {
            __Expression { __String = "std_t30"; __Type = s; },     /* 30% of cycle */
        }
    }
    __Row RowWV {
        __Alias = C;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
        }
        __Compare {
            __EventNames { Entry, Data, Return}
            __Events {
                __UnknownPrevious,
                __CompareOpenValid = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
    }
}
__WaveformTable WFT_WindowLowHigh {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
            __Expression { __String = "std_t20"; __Type = s; }      /* 20% of cycle */
        }
    }
    __Row RowRz {
        __Alias = k, K;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RZ {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "std_t10"; __Type = s; },     /* 10% of cycle */
            __Expression { __String = "std_t50"; __Type = s; }      /* 50% of cycle */
        }
        __Compare Edge {
            __Expression { __String = "std_t00"; __Type = s; },     /* 00% of cycle */
            __Expression { __String = "rz_t30"; __Type = s; }       /* 30% of cycle */
        }
    }
    __Row RowWL {
        __Alias = A;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
        }
        __Compare {
            __EventNames { Entry, Data, Return}
            __Events {
                __UnknownPrevious,
                __CompareOpenLow = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
    }
    __Row RowWH {
        __Alias = B;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
        }
        __Compare {
            __EventNames { Entry, Data, Return}
            __Events {
                __UnknownPrevious,
                __CompareOpenHigh = __Expression { __String = "std_t30"; __Type = s; },
                __CompareClose = __Expression { __String = "std_t90"; __Type = s; }
            }
        }
    }
}
__WaveformTable WFT_InsDrvOff {
    __FormatSet LTXC_Formats;
    __AliasMap WFCompilerAliasMap2;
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
            __Expression { __String = "std_t20"; __Type = s; }      /* 20% of cycle */
        }
    }
    __Row RowDrvOff {
        __Alias = Z;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, Data }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "std_t30"; __Type = s; }
            }
        }
    }
    __Row RowDrvLow {
        __Alias = A;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, Data }
            __Events {
                __UnknownPrevious,
                __DriveLow = __Expression { __String = "std_t30"; __Type = s; }
            }
        }
    }
    __Row RowCompareFloat {
        __Alias = P;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare EdgeFloat {
            __Expression { __String = "std_t40"; __Type = s; },     /* 40% of cycle */
        }
    }
    __Row RowCompareValid {
        __Alias = Q;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IONone;
        __Compare EdgeValid {
            __Expression { __String = "std_t40"; __Type = s; },     /* 40% of cycle */
        }
    }
}
