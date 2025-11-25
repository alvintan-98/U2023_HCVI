Unison:SyntaxRevision7.000000;

__ExternalRef {
   __Path = "./";
   __File = "device.uno";
}



__ExternalRef {
   __Path = "./";
   __File = "captures.uno";
}

__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = GXWFCaptureLIB.utso;
   __Path = "./";
}


__OperatorVariable GX1WFCaptureNegativeTest {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SaveRestoreGX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SaveRestoreD96GX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SaveRestoreNoGX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ProgressCalcGX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGX_D96 {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGX_GX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGX_Compare {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGXMTD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGX_GX_Long {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecGX_LabelStart {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ScopeExecGX_GX {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}


__TestProg GX_WFCaptureTest {
    __ParamCheck = 1;
        __AdapterBoard = D96GX_QuadSites_PerInstrument_Adapterboard;
        __Flow = FlowMain;
        __BinMap = MTD_GXD96_BinMap;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __DatalogObject[0] {
            __Method = LTXC_Datalog;
            __Format = ASCII;
            __Mode = __Immediate;
            __DatalogFilter = __Expression { __String = "Dlog:FilterOn"; }
            __SamplingSize = 1;
            __TestIDFilter = __Expression { __String = "#"; __Mode = Output; }
            __FileFrequency = __Expression { __String = "DlogFreq:Lot"; }
            __Attribute ASCIIDatalogInColumns = __False;
            __Attribute AppendPinName = __True;
            __Attribute EnableDebugText = __False;
            __Attribute EnableVerbose = __True;
            __Attribute EnhancedFunctionalChars = __True;
            __Attribute PerSiteSummary = __True;
            __Attribute UnitAutoscaling = __True;
        }
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 10;
        __CalMethod = __Expression { __String = "CalMethod:Focused"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x80001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "./";
        }
}
__Flow FlowMain {
}

__BinMap MTD_GXD96_BinMap {
    __Bin Pass = 1;
    __Bin MTDGXFail = 2;
    __Bin MTDD96GXFail = 3;
    __Bin MTDGXAPIsFail = 4;
    __Bin MTDD96GXAPIsFail = 5;
    __Bin MTDGXMInstrFail = 6;
    __Bin MTDGXDSPMInstrFail = 7;
    __Bin MTDD96GXMInstrFail = 8;
    __Bin MTDD96GXDSPMInstrFail = 9;
    __Bin OnLoadFail = 10;
    __Bin OnLoadPass = 11;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}

__Bin Pass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin MTDGXFail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96GXFail {
    __Number = 3;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDGXAPIsFail {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96GXAPIsFail {
    __Number = 5;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDGXMInstrFail {
    __Number = 6;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDGXDSPMInstrFail {
    __Number = 7;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96GXMInstrFail {
    __Number = 8;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDD96GXDSPMInstrFail {
    __Number = 9;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__Bin OnLoadFail {
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin OnLoadPass {
    __Number = 11;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin evResetBin {
    __Number = 0;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}

__PatternSetup GX_API_PatSetup {
    __Namespace = "GX_Namespace";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MTD_GX_API {
            __File = "MTD_GX_API";
        }
        __Row MTD_GX_API_Long {
            __File = "MTD_GX_API_Long";
        }
    }
    __PatternBurstList {
		
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row WFT0 {
            WaveformTable0;
        }
        __Row WFT1 {
            WaveformTable1;
        }
        __Row KAPWFT {
            WaveformTable0;
        }
		
    }
}
__PatternSetup STD_GX_API_PatSetup {
    __Namespace = "STD_GX_Namespace";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row GX_API {
            __File = "GX_API";
        }
    }
    __PatternBurstList {
		
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }

    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row WFT0 {
            WaveformTable0;
        }
    }
}


__PatternSetup D96GX_API_PatSetup {
    __Namespace = "D96GX_Namespace";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MTD_D96GX_API {
            __File = "MTD_D96GX_API";
        }
    }
    __PatternBurstList {

    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_D96PinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D0_D96PinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D0_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOn"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row WFT0 {
            WaveformTable0;
        }
        __Row WFT1 {
            WaveformTable1;
        }
    }
}


__WaveformTable WaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row D0_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_D96PinsA+D0_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_D96PinsB+D0_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*4/5"; __Type = s; }
        }
    }
}
__WaveformTable WaveformTable1 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row D0_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_D96PinsA+D0_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W1_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W1_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W1_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_D96PinsB+D0_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*4/5"; __Type = s; }
        }
    }
}
__WaveformTable DSPWaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row D0_DrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D0_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_CmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D0_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*4/5"; __Type = s; }
        }
    }
}
__WaveformTable D96GXDSPWaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __AliasMap LTXC_DigMap = __Expression { __String = "DP_AllPins"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row D0_D96DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_D96PinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8/5"; __Type = s; }
        }
    }
    __Row D0_GXDrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D0_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D1_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1, S, W;
        __Pins = __Expression { __String = "D2_GXPinsA"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "W0_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_D96CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_D96PinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8/5"; __Type = s; }
        }
    }
    __Row D0_GXCmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D0_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D1_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, V, M, X;
        __Pins = __Expression { __String = "D2_GXPinsB"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*4/5"; __Type = s; }
        }
    }
}

__Spec SpecTiming {
    __Category AC_Cat1 {
        W0_per.Typ = "125ns";
        W0_per.Max = "50us";
        W0_t20 = "W0_per*0.2";
        W0_t50 = "W0_per*0.5";
        W1_per = "200ns";
        W1_t20 = "W1_per*0.2";
        W1_t50 = "W1_per*0.5";
    }
    __ParamGlobals {
            W0_per { __Type = s; }
            W0_t20 { __Type = s; }
            W0_t50 { __Type = s; }
            W1_per { __Type = s; }
            W1_t20 { __Type = s; }
            W1_t50 { __Type = s; }
    }
}
__Mask MaskTiming {
    W0_per = Typ;
    W0_t20 = Typ;
    W0_t50 = Typ;
    W1_per = Typ;
    W1_t20 = Typ;
    W1_t50 = Typ;
}
__Mask MaskTiming_Long {
    W0_per = Max;
    W0_t20 = Typ;
    W0_t50 = Typ;
    W1_per = Typ;
    W1_t20 = Typ;
    W1_t50 = Typ;
}


__Spec SpecLevels {
    __Category DC_Cat1 {
        vil = "0V";
        vih = "3V";
        vol = "1V";
        voh = "2V";
        iol = "4mA";
        ioh = "-4mA";
        vref = "vil+(vih-vil) * 0.5";
        vtt = "1V";
        vol_vtt = "1V";
        voh_vtt = "1V";
        PassFlagsArray_GX = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        PassCountsArray_GX = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        PassFlagsArray_D96GX = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        PassCountsArray_D96GX = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailFlagsArray_GX_D5M = "Array(true,true,false,false,true,false,false,true,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        FailCountsArray_GX_D5M = "IntArray(2,2,0,0,4,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailFlagsArray_GX_D8M = "Array(false,false,false,false,false,false,false,false,false,false,true,true,false,true,true,false,false,false,false,false,false,false,false,false)";
        FailCountsArray_GX_D8M = "IntArray(0,0,0,0,0,0,0,0,0,0,2,4,0,5,1,0,0,0,0,0,0,0,0,0)";
        FailFlagsArray_GX_D10M = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,false,true,false,true,false,true)";
        FailCountsArray_GX_D10M = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,2,0,3,0,4)";
        FailFlagsArray_GX = "Array(true,true,true,true,true,true,false,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,false,true)";
        FailCountsArray_GX = "IntArray(2,2,3,2,4,1,0,5,3,2,2,4,0,5,1,1,3,1,2,2,1,3,0,4)";
        FailFlagsArray_IgnoreGX = "Array(true,true,true,true,true,true,false,true,true,true,true,true,false,true,true,true,false,false,false,false,false,false,false,false)";
        FailCountsArray_IgnoreGX = "IntArray(2,1,3,2,1,1,0,1,3,2,1,1,0,1,1,1,0,0,0,0,0,0,0,0)";
        FailFlagsArray_D96GX_D5M = "Array(true,true,false,false,true,false,false,true,false,false,true,true,false,true,true,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        FailCountsArray_D96GX_D5M = "IntArray(1,2,0,0,4,0,0,5,0,0,5,4,0,3,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailFlagsArray_D96GX_D8M = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,true,true,true,true,true,true,true,false,false,false,false,false,false,false,false)";
        FailCountsArray_D96GX_D8M = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,5,4,4,3,3,2,2,0,0,0,0,0,0,0,0)";
        FailFlagsArray_D96GX_D10M = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,true,true,true,true,true,true,true)";
        FailCountsArray_D96GX_D10M = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,3,4,4,5,5)";
        FailFlagsArray_D96GX = "Array(true,true,false,false,true,false,false,true,false,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        FailCountsArray_D96GX = "IntArray(1,2,0,0,4,0,0,5,0,0,5,4,0,3,1,0,5,5,4,4,3,3,4,4,4,4,3,3,4,4,5,5)";
        FailFlagsArray_IgnoreD96GX = "Array(true,true,false,false,true,false,false,true,false,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        FailCountsArray_IgnoreD96GX = "IntArray(1,1,0,0,1,0,0,1,0,0,3,2,0,1,1,0,3,3,3,3,3,3,4,4,1,1,2,2,2,2,2,2)";
        FailFlagsArray_GX_Loop = "Array(true,false,false,false,true,false,false,true,false,true,false,false,false,false,true,false,false,false,true,false,false,true,false,false)";
        FailCountsArray_GX_Loop = "IntArray(1,0,0,0,1,0,0,1,0,1,0,0,0,0,1,0,0,0,1,0,0,1,0,0)";
        FailFlagsArray_D96GX_Loop = "Array(false,false,false,false,false,false,false,false,true,false,false,false,true,false,false,true,false,true,false,false,false,false,true,false,false,false,true,false,false,true,false,false)";
        FailCountsArray_D96GX_Loop = "IntArray(0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,1,0,1,0,0,0,0,1,0,0,0,1,0,0,1,0,0)";
        FailCyclesArray_GX_D5M = "IntArray(1,51,52,53,100)";
        FailCyclesArray_GX_D8M = "IntArray(1,25,26,27,160)";
        FailCyclesArray_GX_D10M = "IntArray(1,76,77,78,200)";
        VecOffSetArray_GX_D5M = "IntArray(0,50,51,52,99)";
        VecOffSetArray_GX_D8M = "IntArray(0,24,25,26,159)";
        VecOffSetArray_GX_D10M = "IntArray(0,75,76,77,199)";
        SourceLineArray_GX_D5M = "IntArray(37,187,190,193,334)";
        SourceLineArray_GX_D8M = "IntArray(356,428,431,434,833)";
        SourceLineArray_GX_D10M = "IntArray(858,1083,1086,1089,1455)";
        FailPinsCountArray_GX_D5M = "IntArray(4,3,2,2,1)";
        FailPinsCountArray_GX_D8M = "IntArray(4,3,2,2,1)";
        FailPinsCountArray_GX_D10M = "IntArray(7,8,5,5,3)";
        PinStatusArray0_GX_D5M = "Array(true,true,true,true,true,true,true,true,false,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_GX_D5M = "Array(true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_GX_D5M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_GX_D5M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_GX_D5M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_GX_D5M = "Array(PinStatusArray0_GX_D5M,PinStatusArray1_GX_D5M,PinStatusArray2_GX_D5M,PinStatusArray3_GX_D5M,PinStatusArray4_GX_D5M)";
        PinStatusArray0_GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,true,false,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_GX_D8M = "Array(PinStatusArray0_GX_D8M,PinStatusArray1_GX_D8M,PinStatusArray2_GX_D8M,PinStatusArray3_GX_D8M,PinStatusArray4_GX_D8M)";
        PinStatusArray0_GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,false,false,false,false,false)";
        PinStatusArray1_GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,false,false,false,false,false,false)";
        PinStatusArray2_GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,false,false,false)";
        PinStatusArray3_GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,false,false,false)";
        PinStatusArray4_GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,false)";
        PinStatusArray_GX_D10M = "Array(PinStatusArray0_GX_D10M,PinStatusArray1_GX_D10M,PinStatusArray2_GX_D10M,PinStatusArray3_GX_D10M,PinStatusArray4_GX_D10M)";
        ExpectedSourceFile_GX_D5M = "'MTD_GX_Fail_D5M_API'";
        ExpectedSourceFile_GX_D8M = "'MTD_GX_Fail_D8M_API'";
        ExpectedSourceFile_GX_D10M = "'MTD_GX_Fail_D10M_API'";
        DatalogString0_GX_D5M = "'PPPPPPPPFFPPFPPF................................'";
        DatalogString1_GX_D5M = "'PPPPPPPPPFPPFPPF................................'";
        DatalogString2_GX_D5M = "'PPPPPPPPPPPPFPPF................................'";
        DatalogString3_GX_D5M = "'PPPPPPPPPPPPFPPF................................'";
        DatalogString4_GX_D5M = "'PPPPPPPPPPPPPPPF................................'";
        DatalogString0_GX_D8M = "'................PPPPPPPPPPFFPFFP................'";
        DatalogString1_GX_D8M = "'................PPPPPPPPPPFFPFPP................'";
        DatalogString2_GX_D8M = "'................PPPPPPPPPPPFPFPP................'";
        DatalogString3_GX_D8M = "'................PPPPPPPPPPPFPFPP................'";
        DatalogString4_GX_D8M = "'................PPPPPPPPPPPPPFPP................'";
        DatalogString0_GX_D10M = "'................................PPPPPPPPPFFFFFFF'";
        DatalogString1_GX_D10M = "'................................PPPPPPPPFFFFFFFF'";
        DatalogString2_GX_D10M = "'................................PPPPPPPPFPPFPFFF'";
        DatalogString3_GX_D10M = "'................................PPPPPPPPPPFPFFFF'";
        DatalogString4_GX_D10M = "'................................PPPPPPPPPPPPFPFF'";
        FailCyclesArray_D96GX_D5M = "IntArray(1,51,52,53,100)";
        FailCyclesArray_D96GX_D8M = "IntArray(1,25,26,27,160)";
        FailCyclesArray_D96GX_D10M = "IntArray(1,76,77,78,200)";
        VecOffSetArray_D96GX_D5M = "IntArray(0,50,51,52,99)";
        VecOffSetArray_D96GX_D8M = "IntArray(0,24,25,26,159)";
        VecOffSetArray_D96GX_D10M = "IntArray(0,75,76,77,199)";
        SourceLineArray_D96GX_D5M = "IntArray(37,187,190,193,334)";
        SourceLineArray_D96GX_D8M = "IntArray(356,428,431,434,833)";
        SourceLineArray_D96GX_D10M = "IntArray(858,1083,1086,1089,1455)";
        FailPinsCountArray_D96GX_D5M = "IntArray(5,4,3,3,2)";
        FailPinsCountArray_D96GX_D8M = "IntArray(4,3,2,2,1)";
        FailPinsCountArray_D96GX_D10M = "IntArray(7,8,5,5,3)";
        PinStatusArray0_D96GX_D5M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_D96GX_D5M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_D96GX_D5M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_D96GX_D5M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_D96GX_D5M = "Array(true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_D96GX_D5M = "Array(PinStatusArray0_D96GX_D5M,PinStatusArray1_D96GX_D5M,PinStatusArray2_D96GX_D5M,PinStatusArray3_D96GX_D5M,PinStatusArray4_D96GX_D5M)";
        PinStatusArray0_D96GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,true,false,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray1_D96GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray2_D96GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray3_D96GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray4_D96GX_D8M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true)";
        PinStatusArray_D96GX_D8M = "Array(PinStatusArray0_D96GX_D8M,PinStatusArray1_D96GX_D8M,PinStatusArray2_D96GX_D8M,PinStatusArray3_D96GX_D8M,PinStatusArray4_D96GX_D8M)";
        PinStatusArray0_D96GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,false,false,false,false,false)";
        PinStatusArray1_D96GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,false,false,false,false,false,false,false)";
        PinStatusArray2_D96GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,true,false,true,false,false,false)";
        PinStatusArray3_D96GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,false,false,false)";
        PinStatusArray4_D96GX_D10M = "Array(true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,true,false,true,false,false)";
        PinStatusArray_D96GX_D10M = "Array(PinStatusArray0_D96GX_D10M,PinStatusArray1_D96GX_D10M,PinStatusArray2_D96GX_D10M,PinStatusArray3_D96GX_D10M,PinStatusArray4_D96GX_D10M)";
        ExpectedSourceFile_D96GX_D5M = "'MTD_D96GX_Fail_D5M_API'";
        ExpectedSourceFile_D96GX_D8M = "'MTD_D96GX_Fail_D8M_API'";
        ExpectedSourceFile_D96GX_D10M = "'MTD_D96GX_Fail_D10M_API'";
        DatalogString0_D96GX_D5M = "'PPPPPPPPFPPPPPPPPPPPPPPPFFPPFPPF................................'";
        DatalogString1_D96GX_D5M = "'PPPPPPPPFPPPPPPPPPPPPPPPPFPPFPPF................................'";
        DatalogString2_D96GX_D5M = "'PPPPPPPPFPPPPPPPPPPPPPPPPPPPFPPF................................'";
        DatalogString3_D96GX_D5M = "'PPPPPPPPFPPPPPPPPPPPPPPPPPPPFPPF................................'";
        DatalogString4_D96GX_D5M = "'PPPPPPPPFPPPPPPPPPPPPPPPPPPPPPPF................................'";
        DatalogString0_D96GX_D8M = "'................................PPPPPPPPPPFFPFFP................'";
        DatalogString1_D96GX_D8M = "'................................PPPPPPPPPPFFPFPP................'";
        DatalogString2_D96GX_D8M = "'................................PPPPPPPPPPPFPFPP................'";
        DatalogString3_D96GX_D8M = "'................................PPPPPPPPPPPFPFPP................'";
        DatalogString4_D96GX_D8M = "'................................PPPPPPPPPPPPPFPP................'";
        DatalogString0_D96GX_D10M = "'................................................PPPPPPPPPFFFFFFF'";
        DatalogString1_D96GX_D10M = "'................................................PPPPPPPPFFFFFFFF'";
        DatalogString2_D96GX_D10M = "'................................................PPPPPPPPFPPFPFFF'";
        DatalogString3_D96GX_D10M = "'................................................PPPPPPPPPPFPFFFF'";
        DatalogString4_D96GX_D10M = "'................................................PPPPPPPPPPPPFPFF'";
        FailFlagsArray_GX_D5M_API = "Array(true,true,false,false,true,false,false,true,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        FailFlagsArray_GX_D8M_API = "Array(false,false,false,false,false,false,false,false,false,false,true,true,false,true,true,false,false,false,false,false,false,false,false,false)";
        FailFlagsArray_GX_D10M_API = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,true,true,true,true,true,true,true)";
        FailCountsArray_GX_D5M_API = "IntArray(1,2,0,0,4,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailCountsArray_GX_D8M_API = "IntArray(0,0,0,0,0,0,0,0,0,0,2,4,0,5,1,0,0,0,0,0,0,0,0,0)";
        FailCountsArray_GX_D10M_API = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,3,4,4,5,5)";
        FailFlagsArray_D96GX_D5M_API = "Array(true,false,false,false,false,false,false,false,true,true,false,false,true,false,false,true,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false)";
        FailFlagsArray_D96GX_D8M_API = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,true,false,true,true,false,false,false,false,false,false,false,false,false)";
        FailFlagsArray_D96GX_D10M_API = "Array(false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,false,true,true,true,true,true,true,true,true)";
        FailCountsArray_D96GX_D5M_API = "IntArray(5,0,0,0,0,0,0,0,1,2,0,0,4,0,0,5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0)";
        FailCountsArray_D96GX_D8M_API = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,4,0,5,1,0,0,0,0,0,0,0,0,0)";
        FailCountsArray_D96GX_D10M_API = "IntArray(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,3,3,4,4,5,5)";
        DomainRatioArray_GX = "IntArray(8,5,4)";
        DomainRatioArray_D96GX = "IntArray(8,5,4)";
        NumDataRatiosArray_GX = "IntArray(1,1,1)";
        NumDataRatiosArray_D96GX = "IntArray(1,1,1)";
        DataRatiosArray_GX = "IntArray(1,1,1)";
        DataRatiosArray_D96GX = "IntArray(1,1,1)";
        NumVectorsArray_GX = "IntArray(100,160,200)";
        NumVectorsArray_D96GX = "IntArray(100,160,200)";
        AliasDataString0_GX = "'10111111HLHHHHHH'";
        AliasDataString0_D96GX = "'10111111HLHHHHHH01011111LHLHHHHH'";
        AliasDataString1_GX = "'11001010HHLLHLHL'";
        AliasDataString1_D96GX = "'11001010HHLLHLHL'";
        AliasDataString2_GX = "'11101000HHHLHLLL'";
        AliasDataString2_D96GX = "'11101000HHHLHLLL'";
        FailFlagsArray_GX_All = "Array(true,true,false,true,false,false,true,true,true,false,false,false,false,false,false,true,true,false,false,true,false,false,false,false)";
        FailCountsArray_GX_All = "IntArray(2,2,0,2,0,0,2,2,2,0,0,0,0,0,0,2,2,0,0,2,0,0,0,0)";
        FailFlagsArray_D96GX_All = "Array(false,false,true,true,false,false,false,false,false,true,false,false,false,true,false,false,true,false,false,false,false,false,false,true,true,false,false,true,false,false,false,false)";
        FailCountsArray_D96GX_All = "IntArray(0,0,2,2,0,0,0,0,0,2,0,0,0,2,0,0,2,0,0,0,0,0,0,2,2,0,0,2,0,0,0,0)";
        DSPSendDataArray_GX_5M = "IntArray(1,2,4,8,16,32,64,128)";
        DSPCaptureDataArray_GX_5M = "IntArray(1,2,4,8,16,32,64,128)";
        DSPCaptureDataArray_D96_5M = "IntArray(1,2,4,8,16,32,64,128)";
        DSPSendDataArray_D96GX_5M = "IntArray(1,2,4,8,16,32,64,128)";
        DSPCaptureDataArray_D96GX_5M = "IntArray(1,2,4,8,16,32,64,128)";
        REGSendDataArray_GX_5M = "IntArray(128,64,32,16,8,4,2,1)";
        REGCaptureDataArray_GX_5M = "IntArray(128,64,32,16,8,4,2,1)";
        REGSendDataArray_D96GX_5M = "IntArray(128,64,32,16,8,4,2,1)";
        REGCaptureDataArray_D96GX_5M = "IntArray(128,64,32,16,8,4,2,1)";
    }
    __ParamGlobals {
            vil { __Type = V; }
            vih { __Type = V; }
            vol { __Type = V; }
            voh { __Type = V; }
            iol { __Type = A; }
            ioh { __Type = A; }
            vref { __Type = V; }
            vtt { __Type = V; }
            vol_vtt { __Type = V; }
            voh_vtt { __Type = V; }
            PassFlagsArray_GX { __Type = BOOLEAN[INTEGER]; }
            PassCountsArray_GX { __Type = INTEGER[INTEGER]; }
            PassFlagsArray_D96GX { __Type = BOOLEAN[INTEGER]; }
            PassCountsArray_D96GX { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_D5M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_D8M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_D10M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_GX { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_IgnoreGX { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_IgnoreGX { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_D5M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_D8M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_D10M { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_IgnoreD96GX { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_IgnoreD96GX { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_GX_Loop { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_Loop { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_Loop { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_Loop { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_GX_D5M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_GX_D8M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_GX_D10M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_GX_D5M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_GX_D8M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_GX_D10M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_GX_D5M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_GX_D8M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_GX_D10M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_GX_D5M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_GX_D8M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_GX_D10M { __Type = INTEGER[INTEGER]; }
            PinStatusArray0_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_GX_D5M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_GX_D8M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_GX_D10M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            ExpectedSourceFile_GX_D5M { __Type = STRING; }
            ExpectedSourceFile_GX_D8M { __Type = STRING; }
            ExpectedSourceFile_GX_D10M { __Type = STRING; }
            DatalogString0_GX_D5M { __Type = STRING; }
            DatalogString1_GX_D5M { __Type = STRING; }
            DatalogString2_GX_D5M { __Type = STRING; }
            DatalogString3_GX_D5M { __Type = STRING; }
            DatalogString4_GX_D5M { __Type = STRING; }
            DatalogString0_GX_D8M { __Type = STRING; }
            DatalogString1_GX_D8M { __Type = STRING; }
            DatalogString2_GX_D8M { __Type = STRING; }
            DatalogString3_GX_D8M { __Type = STRING; }
            DatalogString4_GX_D8M { __Type = STRING; }
            DatalogString0_GX_D10M { __Type = STRING; }
            DatalogString1_GX_D10M { __Type = STRING; }
            DatalogString2_GX_D10M { __Type = STRING; }
            DatalogString3_GX_D10M { __Type = STRING; }
            DatalogString4_GX_D10M { __Type = STRING; }
            FailCyclesArray_D96GX_D5M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_D96GX_D8M { __Type = INTEGER[INTEGER]; }
            FailCyclesArray_D96GX_D10M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_D96GX_D5M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_D96GX_D8M { __Type = INTEGER[INTEGER]; }
            VecOffSetArray_D96GX_D10M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_D96GX_D5M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_D96GX_D8M { __Type = INTEGER[INTEGER]; }
            SourceLineArray_D96GX_D10M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_D96GX_D5M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_D96GX_D8M { __Type = INTEGER[INTEGER]; }
            FailPinsCountArray_D96GX_D10M { __Type = INTEGER[INTEGER]; }
            PinStatusArray0_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_D96GX_D5M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_D96GX_D5M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_D96GX_D8M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_D96GX_D8M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            PinStatusArray0_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray1_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray2_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray3_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray4_D96GX_D10M { __Type = BOOLEAN[INTEGER]; }
            PinStatusArray_D96GX_D10M { __Type = BOOLEAN[INTEGER][INTEGER]; }
            ExpectedSourceFile_D96GX_D5M { __Type = STRING; }
            ExpectedSourceFile_D96GX_D8M { __Type = STRING; }
            ExpectedSourceFile_D96GX_D10M { __Type = STRING; }
            DatalogString0_D96GX_D5M { __Type = STRING; }
            DatalogString1_D96GX_D5M { __Type = STRING; }
            DatalogString2_D96GX_D5M { __Type = STRING; }
            DatalogString3_D96GX_D5M { __Type = STRING; }
            DatalogString4_D96GX_D5M { __Type = STRING; }
            DatalogString0_D96GX_D8M { __Type = STRING; }
            DatalogString1_D96GX_D8M { __Type = STRING; }
            DatalogString2_D96GX_D8M { __Type = STRING; }
            DatalogString3_D96GX_D8M { __Type = STRING; }
            DatalogString4_D96GX_D8M { __Type = STRING; }
            DatalogString0_D96GX_D10M { __Type = STRING; }
            DatalogString1_D96GX_D10M { __Type = STRING; }
            DatalogString2_D96GX_D10M { __Type = STRING; }
            DatalogString3_D96GX_D10M { __Type = STRING; }
            DatalogString4_D96GX_D10M { __Type = STRING; }
            FailFlagsArray_GX_D5M_API { __Type = BOOLEAN[INTEGER]; }
            FailFlagsArray_GX_D8M_API { __Type = BOOLEAN[INTEGER]; }
            FailFlagsArray_GX_D10M_API { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_D5M_API { __Type = INTEGER[INTEGER]; }
            FailCountsArray_GX_D8M_API { __Type = INTEGER[INTEGER]; }
            FailCountsArray_GX_D10M_API { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_D5M_API { __Type = BOOLEAN[INTEGER]; }
            FailFlagsArray_D96GX_D8M_API { __Type = BOOLEAN[INTEGER]; }
            FailFlagsArray_D96GX_D10M_API { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_D5M_API { __Type = INTEGER[INTEGER]; }
            FailCountsArray_D96GX_D8M_API { __Type = INTEGER[INTEGER]; }
            FailCountsArray_D96GX_D10M_API { __Type = INTEGER[INTEGER]; }
            DomainRatioArray_GX { __Type = INTEGER[INTEGER]; }
            DomainRatioArray_D96GX { __Type = INTEGER[INTEGER]; }
            NumDataRatiosArray_GX { __Type = INTEGER[INTEGER]; }
            NumDataRatiosArray_D96GX { __Type = INTEGER[INTEGER]; }
            DataRatiosArray_GX { __Type = INTEGER[INTEGER]; }
            DataRatiosArray_D96GX { __Type = INTEGER[INTEGER]; }
            NumVectorsArray_GX { __Type = INTEGER[INTEGER]; }
            NumVectorsArray_D96GX { __Type = INTEGER[INTEGER]; }
            AliasDataString0_GX { __Type = STRING; }
            AliasDataString0_D96GX { __Type = STRING; }
            AliasDataString1_GX { __Type = STRING; }
            AliasDataString1_D96GX { __Type = STRING; }
            AliasDataString2_GX { __Type = STRING; }
            AliasDataString2_D96GX { __Type = STRING; }
            FailFlagsArray_GX_All { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_GX_All { __Type = INTEGER[INTEGER]; }
            FailFlagsArray_D96GX_All { __Type = BOOLEAN[INTEGER]; }
            FailCountsArray_D96GX_All { __Type = INTEGER[INTEGER]; }
            DSPSendDataArray_GX_5M { __Type = INTEGER[INTEGER]; }
            DSPCaptureDataArray_GX_5M { __Type = INTEGER[INTEGER]; }
            DSPCaptureDataArray_D96_5M { __Type = INTEGER[INTEGER]; }
            DSPSendDataArray_D96GX_5M { __Type = INTEGER[INTEGER]; }
            DSPCaptureDataArray_D96GX_5M { __Type = INTEGER[INTEGER]; }
            REGSendDataArray_GX_5M { __Type = INTEGER[INTEGER]; }
            REGCaptureDataArray_GX_5M { __Type = INTEGER[INTEGER]; }
            REGSendDataArray_D96GX_5M { __Type = INTEGER[INTEGER]; }
            REGCaptureDataArray_D96GX_5M { __Type = INTEGER[INTEGER]; }
    }
}


__Mask MaskLevels {
    vil = Typ;
    vih = Typ;
    vol = Typ;
    voh = Typ;
    iol = Typ;
    ioh = Typ;
    vref = Typ;
    vtt = Typ;
    vol_vtt = Typ;
    voh_vtt = Typ;
    PassFlagsArray_GX = Typ;
    PassCountsArray_GX = Typ;
    PassFlagsArray_D96GX = Typ;
    PassCountsArray_D96GX = Typ;
    FailFlagsArray_GX_D5M = Typ;
    FailCountsArray_GX_D5M = Typ;
    FailFlagsArray_GX_D8M = Typ;
    FailCountsArray_GX_D8M = Typ;
    FailFlagsArray_GX_D10M = Typ;
    FailCountsArray_GX_D10M = Typ;
    FailFlagsArray_GX = Typ;
    FailCountsArray_GX = Typ;
    FailFlagsArray_IgnoreGX = Typ;
    FailCountsArray_IgnoreGX = Typ;
    FailFlagsArray_D96GX_D5M = Typ;
    FailCountsArray_D96GX_D5M = Typ;
    FailFlagsArray_D96GX_D8M = Typ;
    FailCountsArray_D96GX_D8M = Typ;
    FailFlagsArray_D96GX_D10M = Typ;
    FailCountsArray_D96GX_D10M = Typ;
    FailFlagsArray_D96GX = Typ;
    FailCountsArray_D96GX = Typ;
    FailFlagsArray_IgnoreD96GX = Typ;
    FailCountsArray_IgnoreD96GX = Typ;
    FailFlagsArray_GX_Loop = Typ;
    FailCountsArray_GX_Loop = Typ;
    FailFlagsArray_D96GX_Loop = Typ;
    FailCountsArray_D96GX_Loop = Typ;
    FailCyclesArray_GX_D5M = Typ;
    FailCyclesArray_GX_D8M = Typ;
    FailCyclesArray_GX_D10M = Typ;
    VecOffSetArray_GX_D5M = Typ;
    VecOffSetArray_GX_D8M = Typ;
    VecOffSetArray_GX_D10M = Typ;
    SourceLineArray_GX_D5M = Typ;
    SourceLineArray_GX_D8M = Typ;
    SourceLineArray_GX_D10M = Typ;
    FailPinsCountArray_GX_D5M = Typ;
    FailPinsCountArray_GX_D8M = Typ;
    FailPinsCountArray_GX_D10M = Typ;
    PinStatusArray0_GX_D5M = Typ;
    PinStatusArray1_GX_D5M = Typ;
    PinStatusArray2_GX_D5M = Typ;
    PinStatusArray3_GX_D5M = Typ;
    PinStatusArray4_GX_D5M = Typ;
    PinStatusArray_GX_D5M = Typ;
    PinStatusArray0_GX_D8M = Typ;
    PinStatusArray1_GX_D8M = Typ;
    PinStatusArray2_GX_D8M = Typ;
    PinStatusArray3_GX_D8M = Typ;
    PinStatusArray4_GX_D8M = Typ;
    PinStatusArray_GX_D8M = Typ;
    PinStatusArray0_GX_D10M = Typ;
    PinStatusArray1_GX_D10M = Typ;
    PinStatusArray2_GX_D10M = Typ;
    PinStatusArray3_GX_D10M = Typ;
    PinStatusArray4_GX_D10M = Typ;
    PinStatusArray_GX_D10M = Typ;
    ExpectedSourceFile_GX_D5M = Typ;
    ExpectedSourceFile_GX_D8M = Typ;
    ExpectedSourceFile_GX_D10M = Typ;
    DatalogString0_GX_D5M = Typ;
    DatalogString1_GX_D5M = Typ;
    DatalogString2_GX_D5M = Typ;
    DatalogString3_GX_D5M = Typ;
    DatalogString4_GX_D5M = Typ;
    DatalogString0_GX_D8M = Typ;
    DatalogString1_GX_D8M = Typ;
    DatalogString2_GX_D8M = Typ;
    DatalogString3_GX_D8M = Typ;
    DatalogString4_GX_D8M = Typ;
    DatalogString0_GX_D10M = Typ;
    DatalogString1_GX_D10M = Typ;
    DatalogString2_GX_D10M = Typ;
    DatalogString3_GX_D10M = Typ;
    DatalogString4_GX_D10M = Typ;
    FailCyclesArray_D96GX_D5M = Typ;
    FailCyclesArray_D96GX_D8M = Typ;
    FailCyclesArray_D96GX_D10M = Typ;
    VecOffSetArray_D96GX_D5M = Typ;
    VecOffSetArray_D96GX_D8M = Typ;
    VecOffSetArray_D96GX_D10M = Typ;
    SourceLineArray_D96GX_D5M = Typ;
    SourceLineArray_D96GX_D8M = Typ;
    SourceLineArray_D96GX_D10M = Typ;
    FailPinsCountArray_D96GX_D5M = Typ;
    FailPinsCountArray_D96GX_D8M = Typ;
    FailPinsCountArray_D96GX_D10M = Typ;
    PinStatusArray0_D96GX_D5M = Typ;
    PinStatusArray1_D96GX_D5M = Typ;
    PinStatusArray2_D96GX_D5M = Typ;
    PinStatusArray3_D96GX_D5M = Typ;
    PinStatusArray4_D96GX_D5M = Typ;
    PinStatusArray_D96GX_D5M = Typ;
    PinStatusArray0_D96GX_D8M = Typ;
    PinStatusArray1_D96GX_D8M = Typ;
    PinStatusArray2_D96GX_D8M = Typ;
    PinStatusArray3_D96GX_D8M = Typ;
    PinStatusArray4_D96GX_D8M = Typ;
    PinStatusArray_D96GX_D8M = Typ;
    PinStatusArray0_D96GX_D10M = Typ;
    PinStatusArray1_D96GX_D10M = Typ;
    PinStatusArray2_D96GX_D10M = Typ;
    PinStatusArray3_D96GX_D10M = Typ;
    PinStatusArray4_D96GX_D10M = Typ;
    PinStatusArray_D96GX_D10M = Typ;
    ExpectedSourceFile_D96GX_D5M = Typ;
    ExpectedSourceFile_D96GX_D8M = Typ;
    ExpectedSourceFile_D96GX_D10M = Typ;
    DatalogString0_D96GX_D5M = Typ;
    DatalogString1_D96GX_D5M = Typ;
    DatalogString2_D96GX_D5M = Typ;
    DatalogString3_D96GX_D5M = Typ;
    DatalogString4_D96GX_D5M = Typ;
    DatalogString0_D96GX_D8M = Typ;
    DatalogString1_D96GX_D8M = Typ;
    DatalogString2_D96GX_D8M = Typ;
    DatalogString3_D96GX_D8M = Typ;
    DatalogString4_D96GX_D8M = Typ;
    DatalogString0_D96GX_D10M = Typ;
    DatalogString1_D96GX_D10M = Typ;
    DatalogString2_D96GX_D10M = Typ;
    DatalogString3_D96GX_D10M = Typ;
    DatalogString4_D96GX_D10M = Typ;
    FailFlagsArray_GX_D5M_API = Typ;
    FailFlagsArray_GX_D8M_API = Typ;
    FailFlagsArray_GX_D10M_API = Typ;
    FailCountsArray_GX_D5M_API = Typ;
    FailCountsArray_GX_D8M_API = Typ;
    FailCountsArray_GX_D10M_API = Typ;
    FailFlagsArray_D96GX_D5M_API = Typ;
    FailFlagsArray_D96GX_D8M_API = Typ;
    FailFlagsArray_D96GX_D10M_API = Typ;
    FailCountsArray_D96GX_D5M_API = Typ;
    FailCountsArray_D96GX_D8M_API = Typ;
    FailCountsArray_D96GX_D10M_API = Typ;
    DomainRatioArray_GX = Typ;
    DomainRatioArray_D96GX = Typ;
    NumDataRatiosArray_GX = Typ;
    NumDataRatiosArray_D96GX = Typ;
    DataRatiosArray_GX = Typ;
    DataRatiosArray_D96GX = Typ;
    NumVectorsArray_GX = Typ;
    NumVectorsArray_D96GX = Typ;
    AliasDataString0_GX = Typ;
    AliasDataString0_D96GX = Typ;
    AliasDataString1_GX = Typ;
    AliasDataString1_D96GX = Typ;
    AliasDataString2_GX = Typ;
    AliasDataString2_D96GX = Typ;
    FailFlagsArray_GX_All = Typ;
    FailCountsArray_GX_All = Typ;
    FailFlagsArray_D96GX_All = Typ;
    FailCountsArray_D96GX_All = Typ;
    DSPSendDataArray_GX_5M = Typ;
    DSPCaptureDataArray_GX_5M = Typ;
    DSPCaptureDataArray_D96_5M = Typ;
    DSPSendDataArray_D96GX_5M = Typ;
    DSPCaptureDataArray_D96GX_5M = Typ;
    REGSendDataArray_GX_5M = Typ;
    REGCaptureDataArray_GX_5M = Typ;
    REGSendDataArray_D96GX_5M = Typ;
    REGCaptureDataArray_D96GX_5M = Typ;
}
__Levels BasicLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DP_AllPins;
    	__Group = __Expression { __String = "DP_AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
    __Column[1] {
    	__LevelsColumnType = __DigitalType;
    	__Title = GX_AllPins;
    	__Group = __Expression { __String = "GX_AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}
__Levels BasicGXLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = GX_AllPins;
    	__Group = __Expression { __String = "GX_AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}

__Levels AllLevelsZero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DP_AllZero;
    	__Group = __Expression { __String = "DP_AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
    __Column[1] {
    	__LevelsColumnType = __DigitalType;
    	__Title = GX_AllZero;
    	__Group = __Expression { __String = "GX_AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
