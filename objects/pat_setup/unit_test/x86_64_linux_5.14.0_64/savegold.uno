Unison:SyntaxRevision7.000000;
__PatternSetup MPSetupClone {
    __Namespace = "MPSetup";
    __FormatSet Local_Formats;
    __FormatSet Local_Formats2 = __Expression { __String = "AllIns"; }
    __FormatSet Local_Formats3 = __Expression { __String = "AllOuts"; }
    __PatternList {
        __DefaultSourcePath = "../Pattern/PatternSources";
        __DefaultBinaryPath = "../Pattern/PatternBinary";
        __Inherit MPSetup.MPatA2;
        __Inherit MPSetup.MPatB2;
        __Inherit MPSetup1.MPatC;
        __Inherit MPSetup1.MPatD;
    }
    __PatternBurstList {
        __Inherit MPSetup.Burst;
        __Inherit MPSetup1.Burst1;
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __String = "P000"; __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = RZ;
            __CmpFormat = Mask;
            __IOType = IOUnidirect;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "AllOuts"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IOUnidirect;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "AllBids"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IOUnidirect;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __SubRow {
                __Pins = __Expression { __String = "P029"; __Type = PIN; }
                __Termination = __Expression { __String = "Term:HVTT"; __Type = Term:; }
            }
            __SubRow {
                __Pins = __Expression { __String = "P030"; __Type = PIN; }
                __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            }
            __SubRow {
                __Pins = __Expression { __String = "P031"; __Type = PIN; }
                __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            }
        }
    }
    __Clocking {
        __DisplayPeriod = __True;
        __Row TS01 {
            __PrimaryPeriod __T0;
            VLSI_TS01;
        }
        __Row TS01_Scan {
            __PrimaryPeriod __C0;
            VLSI_SCAN_TS01;
        }
        __Row TS01_Scan2 {
            __PrimaryPeriod __T0;
            VLSI_SCAN_TS02;
        }
        __InstrumentRow InstrRow1 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "4GHz"; __Type = ANY_REAL; }
        }
        __SyncRow SyncRow1 {
            __A0 = __Expression { __String = "10MHz"; __Type = ANY_REAL; }
        }
        __SyncRow SyncRow2 {
            __A0 = __Expression { __String = "10MHz"; __Type = ANY_REAL; }
        }
    }
}
