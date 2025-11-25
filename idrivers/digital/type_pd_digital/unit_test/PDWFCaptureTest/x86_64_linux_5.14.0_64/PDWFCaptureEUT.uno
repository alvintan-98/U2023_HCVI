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
   __Cache = PDWFCaptureLIB.utso;
   __Path = "./";
}


__OperatorVariable PD1WFCaptureNegativeTest {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SaveRestorePD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable SaveRestoreNoPD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ProgressCalcPD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecPD_PD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecPD_Compare {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecPDMTD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecPD_PD_Long {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable TrilevelExecPD_LabelStart {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable ScopeExecPD_PD {
    __Comment = "Enable this test";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}


__TestProg PD_WFCaptureTest {
    __ParamCheck = 1;
        __AdapterBoard = PD_4Sites_Adapterboard;
        __Flow = FlowMain;
        __BinMap = MTD_PD_BinMap;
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
        __CalMethod = __Expression { __String = "CalMethod:Standard"; }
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

__BinMap MTD_PD_BinMap {
    __Bin Pass = 1;
    __Bin MTDPDFail = 2;
    __Bin MTDPDAPIsFail = 4;
    __Bin MTDPDMInstrFail = 6;
    __Bin MTDPDDSPMInstrFail = 7;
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
__Bin MTDPDFail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDPDAPIsFail {
    __Number = 4;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDPDMInstrFail {
    __Number = 6;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin MTDPDDSPMInstrFail {
    __Number = 7;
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



__PatternSetup PD_API_PatSetup {
    __Namespace = "PD_Namespace";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row MTD_PD_API {
            __File = "MTD_PD_API";
        }
        __Row MTD_PD_API_Long {
            __File = "MTD_PD_API_Long";
        }
    }
    __PatternBurstList {
		
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_PDDrivePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D0_PDComparePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PDDrivePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D1_PDComparePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D2_PDDrivePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D2_PDComparePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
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
__PatternSetup STD_PD_API_PatSetup {
    __Namespace = "STD_PD_Namespace";
    __FormatSet LTXC_Formats;
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
        __Row PD_API {
            __File = "PD_API";
        }
    }
    __PatternBurstList {
		
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "D0_PDDrivePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
        }
        __Row {
            __Pins = __Expression { __String = "D0_PDComparePins"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:ActiveLoad"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __SourceSyncClockPin = __Expression { __Type = PIN; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = IONone;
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


__WaveformTable WaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __AliasMap InputMap = __Expression { __String = "AllDrivePins"; __Type = PIN; }
    __AliasMap OutputMap = __Expression { __String = "AllComparePins"; __Type = PIN; }
    __T0 = __Expression { __String = "W0_per"; __Type = ANY_REAL; }
    __Row D0_PDDrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D2_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_PDCmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D2_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W0_t50*4/5"; __Type = s; }
        }
    }
}
__WaveformTable WaveformTable1 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __AliasMap InputMap = __Expression { __String = "AllDrivePins"; __Type = PIN; }
    __AliasMap OutputMap = __Expression { __String = "AllComparePins"; __Type = PIN; }
    __T0 = __Expression { __String = "W1_per"; __Type = ANY_REAL; }
    __Row D0_PDDrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D0_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t20*8/5"; __Type = s; }
        }
    }
    __Row D1_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D1_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t20*5/5"; __Type = s; }
        }
    }
    __Row D2_DrvData {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "D2_PDDrivePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t20*4/5"; __Type = s; }
        }
    }
    __Row D0_PDCmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D0_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*8/5"; __Type = s; }
        }
    }
    __Row D1_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D1_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*5/5"; __Type = s; }
        }
    }
    __Row D2_CmpData {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "D2_PDComparePins"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "W1_t50*4/5"; __Type = s; }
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
        /* TODO: put back these two lines and remove the next two lines when FW supports power consumption
        iol = "4mA";
        ioh = "-4mA"; */
        iol = "2mA";
        ioh = "-2mA";
        vref = "vil+(vih-vil) * 0.5";
        vtt = "1V";
        vol_vtt = "1V";
        voh_vtt = "1V";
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
}
__Levels BasicLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = PD_AllPins;
    	__Group = __Expression { __String = "PD_AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "vol"; }
    	Voh = __Expression { __String = "voh"; }
    	Iol = __Expression { __String = "iol"; }
    	Ioh = __Expression { __String = "ioh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}
__Levels BasicPDLevels {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = PD_AllPins;
    	__Group = __Expression { __String = "PD_AllPins"; }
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
    	__Title = PD_AllZero;
    	__Group = __Expression { __String = "PD_AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
