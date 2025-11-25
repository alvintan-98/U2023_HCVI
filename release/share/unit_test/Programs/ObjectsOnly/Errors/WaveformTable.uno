Unison:SyntaxRevision1909.3;

__WaveformTable DoubleVals_wft {
    __Comment = "A WaveformTable object comment in AB";
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __T0 = __Expression { __String = "100ns"; __Type = ANY_REAL; }
    __T0 = __Expression { __String = "100ns"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C2 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __C2 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, D1, D2 }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "10ns"; __Type = s; },
                __DriveData = __Expression { __String = "20ns"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, C1, C2 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "10nS"; __Type = s; },
                __CompareData = __Expression { __String = "80nS"; __Type = s; }
            }
        }
        __SubRow WTR0_0 {
            __Pins = __Expression { __String = "P00"; __Type = PIN; }
            __Drive {
                __Events {
                    __UnknownPrevious,
                    __DriveOn = __Expression { __String = "30nS"; __Type = s; },
                    __DriveData = __Expression { __String = "40nS"; __Type = s; }
                }
            }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __DriveOff = __Expression { __String = "30nS"; __Type = s; },
                    __CompareData = __Expression { __String = "90nS"; __Type = s; }
                }
            }
            __Drive {
                __Events {
                    __UnknownPrevious,
                    __DriveOn = __Expression { __String = "30nS"; __Type = s; },
                    __DriveData = __Expression { __String = "40nS"; __Type = s; }
                }
            }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __DriveOff = __Expression { __String = "30nS"; __Type = s; },
                    __CompareData = __Expression { __String = "90nS"; __Type = s; }
                }
            }
        }
    }
    __Row WTR1 {
        __Alias = c, C;
        __Alias = c, C;
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __IOType = IOUnidirect;
        __IOType = IOUnidirect;
        __Drive RZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "50ns"; __Type = s; }
        }        
    }
}