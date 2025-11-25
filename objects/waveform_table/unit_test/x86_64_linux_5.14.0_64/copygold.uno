Unison:SyntaxRevision6.310000;
__WaveformTable WaveformTable_3_Copy {
    __FormatSet LTXC_Formats;
    __FormatSet FormatSet_1 = __Expression { __String = "AllIns"; __Type = PIN; }
    __FormatSet FormatSet_1 = __Expression { __String = "AllOuts"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap AliasMap_1 = __Expression { __String = "AllIns"; __Type = PIN; }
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
    }
    __Row Row2 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "10nS"; __Type = s; }
        }
    }
}
__WaveformTable WaveformTable_5_Copy {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row2 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "5"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "20nS"; __Type = s; }
        }
    }
    __Inherit WaveformTable_4.Row1;
}
