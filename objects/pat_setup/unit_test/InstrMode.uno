Unison:SyntaxRevision7.000000;
__PatternSetup PatSetup1 {
    __Namespace = "PatSetup1";
    __FormatSet LTXC_Formats;
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllIns"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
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
            __SourceSyncClockPin = __Expression { __Type = PIN; }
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
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IOUnidirect;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'Instrument1:Field1:Val1'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'Instrument2:Field2:Val2'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'Instrument2:Field3:Val1'"; __Type = STRING; }
            __SubRow {
                __Pins = __Expression { __String = "P030"; __Type = PIN; }
                __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            }
            __SubRow {
                __Pins = __Expression { __String = "P031"; __Type = PIN; }
                __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
                __InstrumentMode = __Expression { __String = "'Instrument2:Field2:Val3'"; __Type = STRING; }
            }
        }
    }
}
__ExternalRef {
   __File = "tc_device.uno";
}
