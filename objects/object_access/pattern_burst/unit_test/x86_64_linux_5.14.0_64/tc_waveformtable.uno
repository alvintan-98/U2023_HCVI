Unison:SyntaxRevision1909.3;
__WaveformTable WaveformTable_4 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "10nS"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "50nS"; __Type = s; }
        }
    }
}
