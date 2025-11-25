Unison:SyntaxRevision1909.3;
__WaveformTable WaveformTable_1 {
    __T0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __Row WSR1 {
        __Alias = 0, 1, L, -;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __Drive NRZ {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "22.0ns"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "20ns"; __Type = s; },
            __Expression { __String = "25ns"; __Type = s; }
        }
    }
    __Row WSR2 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __Drive SBC {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "20ns"; __Type = s; },
            __Expression { __String = "60ns"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "11ns"; __Type = s; }
        }
        __SubRow WSR2_7 {
            __Pins = __Expression { __String = "P004"; __Type = PIN; }
            __Compare Edge {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
    __Row WSR3 {
        __Alias = H, M, V;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __Drive RTO {
            __Expression { __String = "15ns"; __Type = s; },
            __Expression { __String = "40ns"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "11ns"; __Type = s; }
        }
        __SubRow WSR3_1 {
            __Pins = __Expression { __String = "P023"; __Type = PIN; }
            __Compare Edge {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
}
__WaveformTable WaveformTable_2 {
    __T0 = __Expression { __String = "40nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __C1 = __Expression { __String = "30nS"; __Type = ANY_REAL; }
    __C3 = __Expression { __String = "40nS"; __Type = ANY_REAL; }
}
__WaveformTable WaveformTable_4 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "10nS"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "50nS"; __Type = s; }
        }
        __SubRow Sub1 {
            __Pins = __Expression { __String = "P016"; __Type = PIN; }
            __Compare Edge {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
}
