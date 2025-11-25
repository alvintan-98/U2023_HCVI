Unison:SyntaxRevision7.000000;

__PinType PinTypeDigital {
    __Type = DigitalPin;
}
__PinType PinTypeVI {
    __Type = VIPin;
}
__PinType PinTypeDSP {
    __Type = DSPPin;
    __Direction = Bidirect;
}

__AdapterBoard AdapterBoard {
	__Pin { __Name = PinAwg1P; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_1_P; }
	}
	__Pin { __Name = PinAwg2P; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_2_P; }
	}
	__Pin { __Name = PinAwg3P; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_3_P; }
	}
	__Pin { __Name = PinAwg4P; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "AWGMW" }; __SlotChannel[1] = @Slot0.AWG_4_P; }
	}
	__Pin { __Name = PinDig1P; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_1_P; }
	}
	__Pin { __Name = PinDig2P; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_2_P; }
	}
	__Pin { __Name = PinDig3P; __XCoord = (0,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_3_P; }
	}
	__Pin { __Name = PinDig4P; __XCoord = (100,0); __Shape = 16; __PinType = PinTypeDSP; 
		__Connection[0] { __Instrument { "DIGMW" }; __SlotChannel[1] = @Slot0.DIG_4_P; }
	}
	__Pin { __Name = P000; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_1; }
	}
	__Pin { __Name = P001; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_2; }
	}
	__Pin { __Name = P002; __XCoord = (0,0); __Shape = 0; __PinType = PinTypeVI; 
		__Connection[0] { __Instrument { "PD3x" }; __SlotChannel[1] = @Slot0.VI_3; }
	}
	
	__SyncToConfig = __True;
}


__PinGroup PinGroupAwgPins {
	__Group = __Expression { __String = "PinAwg1P+PinAwg2P+PinAwg3P+PinAwg4P"; }
}
__PinGroup PinGroupDigPins {
	__Group = __Expression { __String = "PinDig1P+PinDig2P+PinDig3P+PinDig4P"; }
}

__PinGroup PinGroupDspPins {
	__Group = __Expression { __String = "PinGroupAwgPins+PinGroupDigPins"; }
}

__PinGroup PinGroupSyncSrc {
	__Group = __Expression { __String = "P000+P001+P002"; }
}

__PinGroup AllPins {
	__Group = __Expression { __String = "P000+P001+P002"; }
}

__OperatorVariable TPins {
    __Comment = "";
    __Expression = __Expression { __String = "PinGroupSyncSrc"; }
    __UserMode = Production;
}
__OperatorVariable DoFoc {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable ForceFail {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__ExternalRef {
   __Type = __UnitTestLibrary;
   __Cache = PDSyncTestEUTLIB.utso;
   __Path = "./";
}
__Spec SpecTiming {
    __Category Fmt_200MHz {
        t_freq = "200MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        std_per2 = "ticks * 20";
        ioedge0 = "ticks * 1";
        dredge0 = "ticks * 2";
        rtedge0 = "ticks * 6";
        cpedge0 = "ticks * 3";
    }
    __Category Fmt_10MHz {
        __Inherit Fmt_200MHz;
        t_freq = "10MHz";
    }
    __Category Fmt_2Mhz {
        __Inherit Fmt_200MHz;
        t_freq = "2MHz";
    }
    __ParamGlobals {
            t_freq { __Type = Hz; }
            ticks { __Type = s; }
            std_per { __Type = s; }
            std_per2 { __Type = s; }
            ioedge0 { __Type = s; }
            dredge0 { __Type = s; }
            rtedge0 { __Type = s; }
            cpedge0 { __Type = s; }
    }
}

__Mask MaskTiming {
    t_freq = Typ;
    ticks = Typ;
    std_per = Typ;
    std_per2 = Typ;
    ioedge0 = Typ;
    dredge0 = Typ;
    rtedge0 = Typ;
    cpedge0 = Typ;
}

        
__Spec SpecLevels {
    __Category DCCat1 {
        vil = "0.1V";
        vih = "3V";
        vol = "1.2V";
        voh = "1.8V";
        vref = "1.5V";
    }
    __ParamGlobals {
            vil { __Type = V; }
            vih { __Type = V; }
            vol { __Type = V; }
            voh { __Type = V; }
            vref { __Type = V; }
    }
}

__Mask MaskLevels {
    vil = Typ;
    vih = Typ;
    vol = Typ;
    voh = Typ;
    vref = Typ;
}

__Levels Levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = AllPins;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "vil"; }
    	Vih = __Expression { __String = "vih"; }
    	Vol = __Expression { __String = "if(ForceFail,-200mV,vol)"; }
    	Voh = __Expression { __String = "voh"; }
    	Vref = __Expression { __String = "vref"; }
    }
}


__Flow SyncTestFlow {
    OnStart = SyncTestFlow_OnStart;
    OnReset = evDefaultReset;
    OnInitFlow = SyncTestFlow_OnInitFlow;
    __LoopNotify = __False;
}

__SubFlow SyncTestFlow_OnStart {
    __TestGroup TestGroupSyncPin {
        __XCoord = (49,42);
        __Port[0] {
            __PortPosition = 85;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __SpecPairs {
            SpecTiming = __Expression { __String = "SpecTiming.Fmt_2Mhz"; __Type = INTEGER; }
            SpecLevels = __Expression { __String = "SpecLevels.DCCat1"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __Exec = __Test {
            __Entry[0] = SyncTablePin;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __TestGroup TestGroupSyncPattern {
        __XCoord = (201,43);
        __Port[0] {
            __PortPosition = 88;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 273;
        __SpecPairs {
            SpecTiming = __Expression { __String = "SpecTiming.Fmt_2Mhz"; __Type = INTEGER; }
            SpecLevels = __Expression { __String = "SpecLevels.DCCat1"; __Type = INTEGER; }
        }
        __TestID = "1000000";
        __Exec = __Test {
            __Mask[0] = MaskTiming;
            __Mask[1] = MaskLevels;
            __Entry[0] = Levels1;
            __Entry[1] = SyncTablePattern;
            __Entry[2] = PatternSetupNegConnect;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __TestGroup TestGroupMultiTrig {
        __XCoord = (361,44);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 181;
        }
        __InputPosition = 275;
        __SpecPairs {
            SpecTiming = __Expression { __String = "SpecTiming.Fmt_2Mhz"; __Type = INTEGER; }
            SpecLevels = __Expression { __String = "SpecLevels.DCCat1"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __Exec = __Test {
            __Mask[0] = MaskTiming;
            __Mask[1] = MaskLevels;
            __Entry[0] = Levels1;
            __Entry[1] = SyncTableMultiTrig;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block1;
                __EnableExpression = __Expression { __String = "FALSE"; }
            }
        }
    }
    __Node BinPass_53 {
        __XCoord = (379,211);
        __InputPosition = 357;
        __TestID = "";
        __Exec = BinPass;
    }
    __Node BinSync1Fail_47 {
        __XCoord = (198,208);
        __InputPosition = 0;
        __TestID = "";
        __Exec = BinFail;
    }
    __StartNode = TestGroupSyncPin;
    __PortConnections {
        TestGroupSyncPin __Port[0] = TestGroupSyncPattern;
        TestGroupSyncPin __Port[1] = BinSync1Fail_47;
        TestGroupSyncPattern __Port[0] = TestGroupMultiTrig;
        TestGroupSyncPattern __Port[1] = BinSync1Fail_47;
        TestGroupMultiTrig __Port[0] = BinPass_53;
        TestGroupMultiTrig __Port[1] = BinSync1Fail_47;
    }
}
__SubFlow evDefaultReset {
    __Node evResetBin_45 {
        __XCoord = (-1,-1);
        __TestID = "\'33\'";
        __Exec = evResetBin;
    }
    __StartNode = evResetBin_45;
}
__SubFlow SyncTestFlow_OnInitFlow {
    __Node SyncTestFlow_OnInitFlow_0_11 {
        __XCoord = (28,615);
        __TestID = "31";
        __PortSelect = "0";
    }
    __Node SyncTestFlow_OnInitFlow_0_12 {
        __XCoord = (167,615);
        __TestID = "6";
        __PortSelect = "0";
    }
    __StartNode = SyncTestFlow_OnInitFlow_0_11;
}

__Bin BinPass {
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BinFail {
    __Number = 2;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin evResetBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 0;
}
__BinMap PWTDemo_BM {
    __Bin BinPass = 1;
    __Bin BinFail = 2;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__TestProg PDSyncTestEUT {
    __ParamCheck = 1;
        __OperatorVariable[0] = TPins;
        __OperatorVariable[1] = DoFoc;
        __OperatorVariable[2] = ForceFail;
        __AdapterBoard = AdapterBoard;
        __Flow = SyncTestFlow;
        __BinMap = PWTDemo_BM;
        __Mode = 0x00000000, 0x00000000, 0x80000000;
        __CollectTestSummaryInfo = __True;
        __FunctionalFails = 5;
        __CalMethod = __Expression { __String = "CalMethod:Focused"; }
        __IOStreamList[0] {
           __IOStreamType = DataViewIO;
           __IOStreamCode = 0x00001bff;
        }
        __LotTypeSummary = "Lot";
        __ReportSummary = "Final";
        __ShowAllExecTime = __False;
        __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/methods";
          "$CUSTOMER_DIR/unison/ltx/libraries";
          "$CUSTOMER_DIR/unison/site/methods";
          "$CUSTOMER_DIR/unison/site/libraries";
          "./";
        }
}

__SyncTable SyncTableDelete {
    __SyncRow SyncRowPin1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P000"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRowPin2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P001"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRowPin3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P002"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
}

__SyncTable SyncTableNoConnect {
    __SyncRow SyncRowNoConnect {
        __SyncType = __Expression { __String = "SyncType:NoConnect"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P000"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinDig1P"; __Type = PIN; }
    }
}

__SyncTable SyncTablePin {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P000"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinAwg1P"; __Type = PIN; }
    }
    __SyncRow Sync2 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P001"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinAwg2P"; __Type = PIN; }
    }
    __SyncRow Sync3 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "P001"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "PinDig1P"; __Type = PIN; }
    }
}

__SyncTable SyncTablePattern {
    __SyncRow SyncRowNegConnect1 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRowNegConnect2 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
}

__SyncTable SyncTableMultiTrig {
    __SyncRow SyncRow0 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow1 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow2 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow3 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow4 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow5 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow6 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow7 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
    __SyncRow SyncRow8 {
        __SyncType = __Expression { __String = "SyncType:Pattern"; __Type = SyncType:; }
        __DestinationPins = __Expression { __String = "PinGroupDspPins"; __Type = PIN; }
    }
}

__PatternSetup PatternSetupNegConnect {
    __Namespace = "NegConnect";
    __PatternList {
        __DefaultSourcePath = "./";
        __DefaultBinaryPath = "./UPF";
        __Row PatternNegConnect1 {
            __File = "PatternNegConnect1";
        }
        __Row PatternNegConnect2 {
            __File = "PatternNegConnect2";
        }
    }
    __PatternBurstList {
        __PatternBurst PatternBurstNegConnect1 {
            __Row {
                __Pattern = PatternNegConnect1;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
        __PatternBurst PatternBurstNegConnect2 {
            __Row {
                __Pattern = PatternNegConnect2;
                __Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
            }
        }
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "PinGroupSyncSrc"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:DriveOff"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
            __IOType = Unidirect;
            __InstrumentMode = __Expression { __String = "'GX1:PowerMode:HighSpeed'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row W0 {
            WaveformTable0;
        }
    }
}

__WaveformTable WaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
    __Row r1 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Compare Edge {
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
}

