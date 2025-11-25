Unison:SyntaxRevision6.310000;
__WaveformTable WaveformTable_1 {
    __T0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __Row WSR1 {
        __Alias = 0, 1, L, -;
        __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
        __IOType = IOInput;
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
        __IOType = IOOutput;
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
        __IOType = IOOutput;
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
    __T0 = __Expression { __String = "100nS"; __Type = ANY_REAL; }
    __Row Row1 {
        __Alias = 0, 1, L, H, M, V, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __Drive {
            __Events {
                __DriveOn = __Expression { __String = "0nS"; __Type = s; },
                __DriveData = __Expression { __String = "10nS"; __Type = s; }
            }
        }
        __Compare {
            __Events {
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
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData,  }
    }
}
__AliasMap AliasMap_1 {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias M { __Data = 256; __Direction = Output; __Source = Pat; }
        __Alias V { __Data = 257; __Direction = Output; __Source = Pat; }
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
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "10nS"; __Type = s; }
        }
    }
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
}
