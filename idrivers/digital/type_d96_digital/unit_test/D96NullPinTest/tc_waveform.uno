Unison:SyntaxRevision6.310000;
__AliasMap WFCompilerAliasMap {
    __Group {
        __NumData = 1;
        __Alias 0 {  __Data = 0;  __Direction = Input;  __Source = Pat; }
        __Alias 1 {  __Data = 1;  __Direction = Input;  __Source = Pat; }
        __Alias L {  __Data = 0;  __Direction = Output;  __Source = Pat; }
        __Alias H {  __Data = 1;  __Direction = Output;  __Source = Pat; }
        __Alias x {  __Data = -1; __Direction = Mask;  __Source = Pat; }
        __Alias X {  __Data = -1; __Direction = Mask;  __Source = Pat; }
    }
}
__WaveformTable Wft0_timing {
    __FormatSet LTXC_Formats; 
    __AliasMap WFCompilerAliasMap;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __Row RzNorm {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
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
    }
}
