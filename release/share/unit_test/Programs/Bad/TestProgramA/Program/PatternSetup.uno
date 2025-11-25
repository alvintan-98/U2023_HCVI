Unison:SyntaxRevision1909.3;

__WaveformTable dummy_wftable_00 {
    __AliasMap LTXC_DigMap;
}
__WaveformTable dummy_wftable_01 {
    __AliasMap LTXC_DigMap;
}
__WaveformTable dummy_wftable_02 {
    __AliasMap LTXC_DigMap;
}
__WaveformTable dummy_wftable_03 {
    __AliasMap LTXC_DigMap;
}

__PatternSetup PSetupNonExistingInOther_B {
    __Namespace = "Pluto";
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
        __Row Pat_10 {
            __File = "Pat_10";
            __Path = "../Patterns/PatternSource";
            __CachePath = "../Patterns/PatternBinary";
        }
        __Row Pat_01 {
            __File = "Pat_01";
            __Path = "../Patterns/PatternSource";
            __CachePath = "../Patterns/PatternBinary";
        }
    }
    __PatternBurstList {
        __PatternBurst Burst_10 {
            __Row {
                __Pattern = Pat_10;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst Burst_01 {
            __Row {
                __Pattern = Pat_01;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "Lbus"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
            __SubRow {
                __Pins = __Expression { __String = "P01"; __Type = PIN; }
                __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
                __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
                __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
                __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
                __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            }
        }
    }
    __Clocking {
        __Row WFT0 {
            dummy_wftable_00;
        }
    }
}

__PatternSetup PSetupEverythingIsSameInOther_AB {
    __Comment = "This object is the same in both versions A and B";
    __Namespace = "Mars";
    __PatternList {
        __DefaultSourcePath = "../Patterns/PatternSource";
        __DefaultBinaryPath = "../Patterns/PatternBinary";
        __Row Pat_04 {
            __PerSite = __True;
            __File = "Pat_04";
            __Path = "../Patterns/PatternSource";
            __CachePath = "../Patterns/PatternBinary";
        }
        __Row Pat_03 {
            __PerSite = __True;
            __File = "Pat_03";
            __Path = "../Patterns/PatternSource";
            __CachePath = "../Patterns/PatternBinary";
        }
    }
    __PatternBurstList {
        __PatternBurst Burst_04 {
            __Row {
                __Pattern = Pat_04;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst Burst_03 {
            __Row {
                __Pattern = Pat_03;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "P00 + P01"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __Row WFT1 {
            dummy_wftable_01;
        }
        __Row WFT0 {
            dummy_wftable_00;
        }
        __InstrumentRow Row_01 {
            __Pins = __Expression { __String = "P01"; __Type = PIN; }
            __T0 = __Expression { __String = "45nS"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row_00 {
            __Pins = __Expression { __String = "P00"; __Type = PIN; }
            __T0 = __Expression { __String = "44nS"; __Type = ANY_REAL; }
        }
        __SyncRow Sync_02 {
            __A0 = __Expression { __String = "89nS"; __Type = ANY_REAL; }
        }
        __SyncRow Sync_01 {
            __A0 = __Expression { __String = "88nS"; __Type = ANY_REAL; }
        }
    }
}
