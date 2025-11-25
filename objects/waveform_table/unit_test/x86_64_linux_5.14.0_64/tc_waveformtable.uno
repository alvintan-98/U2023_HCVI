Unison:SyntaxRevision7.000000;
__WaveformTable WaveformTable_1 {
    __T0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __Row WSR1 {
        __Alias = 0, 1, L, -;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "22.0ns"; __Type = s; }
        }
        __Compare EDGE {
            __Expression { __String = "20ns"; __Type = s; },
            __Expression { __String = "25ns"; __Type = s; }
        }
    }
    __Row WSR2 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive SBC {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "20ns"; __Type = s; },
            __Expression { __String = "60ns"; __Type = s; }
        }
        __Compare EDGE {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "11ns"; __Type = s; }
        }
        __SubRow WSR2_7 {
            __Pins = __Expression { __String = "P004"; __Type = PIN; }
            __Compare EDGE {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
    __Row WSR3 {
        __Alias = H, M, V;
        __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive RTO {
            __Expression { __String = "15ns"; __Type = s; },
            __Expression { __String = "40ns"; __Type = s; }
        }
        __Compare EDGE {
            __Expression { __String = "0ns"; __Type = s; },
            __Expression { __String = "11ns"; __Type = s; }
        }
        __SubRow WSR3_1 {
            __Pins = __Expression { __String = "P023"; __Type = PIN; }
            __Compare EDGE {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
}
__WaveformTable WaveformTable_2 {
    __T0 = __Expression { __String = "60nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __C1 = __Expression { __String = "30nS"; __Type = ANY_REAL; }
    __C3 = __Expression { __String = "40nS"; __Type = ANY_REAL; }
}
__WaveformTable Format_TS1 {
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __C2 = __Expression { __String = "2mS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H, M, V, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "0nS"; __Type = s; },
            ,
            __Expression { __String = "10nS"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "50nS"; __Type = s; }
        }
    }
}
__WaveformTable Event_TS1 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H, M, V, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, D1, D2 }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "0nS"; __Type = s; },
                __DriveData = __Expression { __String = "10nS"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, C1, C2 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "0nS"; __Type = s; },
                __CompareData = __Expression { __String = "50nS"; __Type = s; }
            }
        }
        __SubRow EventSub1 {
            __Pins = __Expression { __String = "P016"; __Type = PIN; }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __CompareData = __Expression { __String = "60ns"; __Type = s; }
                }
            }
        }
    }
}

__FormatSet FormatSet_1 {
    __Format NRZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData }
    }
}
__FormatSet FormatSet_2 {
    __Format NRZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData }
    }
}
__AliasMap AliasMap_1 {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
    }
}
__AliasMap AliasMap_2 {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = __MidBand; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = __Valid; __Direction = Output; __Source = Pat; }
    }
}
__WaveformTable WaveformTable_3 {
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
__WaveformTable WaveformTable_4 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "200nS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H, D, R;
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
            __Compare EdgeHigh {
                __Expression { __String = "10ns"; __Type = s; },
                __Expression { __String = "25ns"; __Type = s; }
            }
        }
    }
}
__WaveformTable WaveformTable_5 {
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
__WaveformTable WaveformTable_7 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row2 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "P000"; __Type = PIN; }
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
}
__WaveformTable WaveformTable_8 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Inherit WaveformTable_4.Row1;
    __Inherit WaveformTable_5.Row2;
    __Inherit WaveformTable_7.Row2;
    __Row Row3 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "P001"; __Type = PIN; }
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
}
__WaveformTable WaveformTable_Clk {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive CLK2 {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "10nS"; __Type = s; },
            __Expression { __String = "20nS"; __Type = s; },
            __Expression { __String = "30nS"; __Type = s; }
        }
    }
}
// invalid for multiple FormatSets & AliasMaps in a row
__WaveformTable WaveformTable_Multi {
    __FormatSet LTXC_Formats;
    __FormatSet FormatSet_2 = __Expression { __String = "AllIns"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap AliasMap_2 = __Expression { __String = "AllIns"; __Type = PIN; }
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "1mS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive NRZ {
            __Expression { __String = "10nS"; __Type = s; }
        }
    }
}
