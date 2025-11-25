Unison:U1.0b:S5.1;

__TestProg CTest {
    __AdapterBoard = OneToOne;
    __Flow = MainFlow;
    __SearchPaths {
          "$CUSTOMER_DIR/unison/ltx/libraries";
    }
}
__PinType null_pt {
    __Type = NullPin;
}
__PinType diag_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}
__AdapterBoard OneToOne {
	__Pin { __Name = A00; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_0; __SlotChannel[2] = Slot1.DP_32; }
	}
	__Pin { __Name = A01; __XCoord = (600,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_1; __SlotChannel[2] = Slot1.DP_33; }
	}
	__Pin { __Name = A02; __XCoord = (720,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_2; __SlotChannel[2] = Slot1.DP_34; }
	}
	__Pin { __Name = A03; __XCoord = (840,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_3; __SlotChannel[2] = Slot1.DP_35; }
	}
	__Pin { __Name = A04; __XCoord = (960,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_4; __SlotChannel[2] = Slot1.DP_36; }
	}
	__Pin { __Name = A05; __XCoord = (1080,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_5; __SlotChannel[2] = Slot1.DP_37; }
	}
	__Pin { __Name = A06; __XCoord = (1200,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_6; __SlotChannel[2] = Slot1.DP_38; }
	}
	__Pin { __Name = A07; __XCoord = (1320,0); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_7; __SlotChannel[2] = Slot1.DP_39; }
	}
	__Pin { __Name = A08; __XCoord = (480,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_8; __SlotChannel[2] = Slot1.DP_40; }
	}
	__Pin { __Name = A09; __XCoord = (600,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_9; __SlotChannel[2] = Slot1.DP_41; }
	}
	__Pin { __Name = A10; __XCoord = (720,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_10; __SlotChannel[2] = Slot1.DP_42; }
	}
	__Pin { __Name = A11; __XCoord = (840,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_11; __SlotChannel[2] = Slot1.DP_43; }
	}
	__Pin { __Name = A12; __XCoord = (960,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_12; __SlotChannel[2] = Slot1.DP_44; }
	}
	__Pin { __Name = A13; __XCoord = (1080,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_45; __SlotChannel[2] = Slot1.DP_13; }
	}
	__Pin { __Name = A14; __XCoord = (1200,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_14; __SlotChannel[2] = Slot1.DP_46; }
	}
	__Pin { __Name = A15; __XCoord = (1320,120); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_15; __SlotChannel[2] = Slot1.DP_47; }
	}
	__Pin { __Name = B00; __XCoord = (480,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_16; __SlotChannel[2] = Slot1.DP_48; }
	}
	__Pin { __Name = B01; __XCoord = (600,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_17; __SlotChannel[2] = Slot1.DP_49; }
	}
	__Pin { __Name = B02; __XCoord = (720,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_18; __SlotChannel[2] = Slot1.DP_50; }
	}
	__Pin { __Name = B03; __XCoord = (840,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_19; __SlotChannel[2] = Slot1.DP_51; }
	}
	__Pin { __Name = B04; __XCoord = (960,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_20; __SlotChannel[2] = Slot1.DP_52; }
	}
	__Pin { __Name = B05; __XCoord = (1080,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_21; __SlotChannel[2] = Slot1.DP_53; }
	}
	__Pin { __Name = B06; __XCoord = (1200,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_22; __SlotChannel[2] = Slot1.DP_54; }
	}
	__Pin { __Name = B07; __XCoord = (1320,240); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_23; __SlotChannel[2] = Slot1.DP_55; }
	}
	__Pin { __Name = B08; __XCoord = (480,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_24; __SlotChannel[2] = Slot1.DP_56; }
	}
	__Pin { __Name = B09; __XCoord = (600,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_25; __SlotChannel[2] = Slot1.DP_57; }
	}
	__Pin { __Name = B10; __XCoord = (720,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_26; __SlotChannel[2] = Slot1.DP_58; }
	}
	__Pin { __Name = B11; __XCoord = (840,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_27; __SlotChannel[2] = Slot1.DP_59; }
	}
	__Pin { __Name = B12; __XCoord = (960,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_28; __SlotChannel[2] = Slot1.DP_60; }
	}
	__Pin { __Name = B13; __XCoord = (1080,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_29; __SlotChannel[2] = Slot1.DP_61; }
	}
	__Pin { __Name = B14; __XCoord = (1200,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_30; __SlotChannel[2] = Slot1.DP_62; }
	}
	__Pin { __Name = B15; __XCoord = (1320,360); __Shape = 16; __PinType = diag_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_31; __SlotChannel[2] = Slot1.DP_63; }
	}
	__MaxSite = 2;
}
__PinGroup Abus {
	__Group = __Expression { __String = " A00+A01+A02+A03+A04+A05+A06+A07+A08+A09+A10+A11+A12+A13+A14+A15"; }
}
__PinGroup Bbus {
	__Group = __Expression { __String = " B00+B01+B02+B03+B04+B05+B06+B07+B08+B09+B10+B11+B12+B13+B14+B15"; }
}
__PinGroup DataPins {
	__Group = __Expression { __String = " Abus+Bbus"; }
}
__PinGroup AllPins {
	__Group = __Expression { __String = "DataPins"; }
}
__PinGroup ABeven {
	__Group = __Expression { __String = " A00+A02+A04+A06+A08+A10+A12+A14"; }
}
__PinGroup ABodd {
	__Group = __Expression { __String = " A01+A03+A05+A07+A09+A11+A13+A15"; }
}
__Spec time_specs {
    __Category Fmt_10MHz {
        t_freq = "10MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        off_time = "ticks";
        anrz_on = "ticks";
        zt1 = "ticks";
        zt2 = "ticks * 7";
        zt5 = "ticks * 3";
        st1 = "ticks * 3";
        st2 = "ticks * 5";
        st3 = "ticks";
        st5 = "ticks * 4";
        nt1 = "ticks";
        nt5 = "ticks * 8";
    }
    __Category Fmt_1Mhz {
        t_freq = "2MHz";
        ticks = "1 / (t_freq * 10)";
        std_per = "ticks * 10";
        off_time = "ticks";
        anrz_on = "ticks";
        zt1 = "ticks";
        zt2 = "ticks * 7";
        zt5 = "ticks * 3";
        st1 = "ticks * 3";
        st2 = "ticks * 5";
        st3 = "ticks";
        st5 = "ticks * 4";
        nt1 = "ticks";
        nt5 = "ticks * 8";
    }
    __ParamGlobals {
            t_freq { __Type = Hz; }
            ticks { __Type = s; }
            std_per { __Type = s; }
            off_time { __Type = s; }
            anrz_on { __Type = s; }
            zt1 { __Type = s; }
            zt2 { __Type = s; }
            zt5 { __Type = s; }
            st1 { __Type = s; }
            st2 { __Type = s; }
            st3 { __Type = s; }
            st5 { __Type = s; }
            nt1 { __Type = s; }
         __BlankLine ;
            nt5 { __Type = s; }
    }
}
__Mask Mask1 {
    t_freq = Typ;
    ticks = Typ;
    std_per = Typ;
    off_time = Typ;
    anrz_on = Typ;
    zt1 = Typ;
    zt2 = Typ;
    zt5 = Typ;
    st1 = Typ;
    st2 = Typ;
    st3 = Typ;
    st5 = Typ;
    nt1 = Typ;
    nt5 = Typ;
}
__PatternSetup PatSetup1 {
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "Abus"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFT1 {
            WaveformTable1;
        }
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "ABeven+ABodd"; __Type = PIN; }
            __T0 = __Expression { __String = "2GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow IRow1 {
            __Pins = __Expression { __String = "Abus+Bbus"; __Type = PIN; }
            __T0 = __Expression { __String = "100MHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PatSetup2 {
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "Abus"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFT2 {
            WaveformTable4;
        }
        __InstrumentRow InstrRow2 {
            __Pins = __Expression { __String = "Abus"; __Type = PIN; }
            __T0 = __Expression { __String = "200MHz"; __Type = ANY_REAL; }
        }
        __SyncRow SyncRow2 {
            __A0 = __Expression { __String = "20MHz"; __Type = ANY_REAL; }
        }
    }
}
__PatternSetup MSDI_OddEven {
    __PatternList {
        __DefaultSourcePath = "";
        __DefaultBinaryPath = "";
    }
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "ABeven-A00"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "ABodd-A01"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "A00"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
        __Row {
            __Pins = __Expression { __String = "A01"; __Type = PIN; }
            __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __InstrumentMode = __Expression { __String = "'GX1:PWRMODE:HISPEED'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'GX1:SLEWRATE:MAX'"; __Type = STRING; }
            __InstrumentMode = __Expression { __String = "'MP1:EXT_XOR:DISABLED'"; __Type = STRING; }
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __Row WFT0 {
            WaveformTable0;
        }
        __InstrumentRow InstrRow1 {
            __Pins = __Expression { __String = "ABeven+ABodd"; __Type = PIN; }
            __T0 = __Expression { __String = "100MHz"; __Type = ANY_REAL; }
        }
        __SyncRow SyncRow1 {
            __A0 = __Expression { __String = "10MHz"; __Type = ANY_REAL; }
        }
    }
}
__WaveformTable WaveformTable0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "50ns"; }
    __C0 = __Expression { __String = "25ns"; }
    __Row TSR1 {
        __Pins = __Expression { __String = "ABeven"; }
        __Drive NRZ {
            __Expression { __String = "0ns"; },
            __Expression { __String = "22.0nS"; }
        }
        __Compare Edge {
            __Expression { __String = "20ns"; },
            __Expression { __String = "25ns"; }
        }
    }
    __Row TSR2 {
        __Pins = __Expression { __String = "ABodd"; }
        __Drive SBC {
            __Expression { __String = "0ns"; },
            __Expression { __String = "20ns"; },
            __Expression { __String = "60ns"; }
        }
        __Compare Edge {
            __Expression { __String = "0ns"; },
            __Expression { __String = "11ns"; }
        }
        __SubRow TSR2_7 {
            __Pins = __Expression { __String = "A01"; }
            __Compare Edge {
                __Expression { __String = "10ns"; },
                __Expression { __String = "25ns"; }
            }
        }
    }
}
__WaveformTable WaveformTable1 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "200ns"; }
    __Row TSR0 {
        __Pins = __Expression { __String = "ABeven"; }
        __Drive RZ {
            __Expression { __String = "0ns"; },
            __Expression { __String = "50ns"; }
        }
        __Compare Edge {
            __Expression { __String = "80ns"; },
            __Expression { __String = "51ns"; }
        }
    }
    __Row TSR1 {
        __Pins = __Expression { __String = "ABodd"; }
        __Drive RO {
            __Expression { __String = "0ns"; },
            __Expression { __String = "0ns"; },
            __Expression { __String = ".T0"; }
        }
        __Compare Window {
            __Expression { __String = "79ns"; },
            __Expression { __String = "95ns"; },
            __Expression { __String = ".T0"; }
        }
    }
}
__WaveformTable WaveformTable2 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "200ns"; }
    __C1 = __Expression { __String = "100ns"; }
}
__WaveformTable WaveformTable3 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "100ns"; }
    __C2 = __Expression { __String = "50ns"; }
    __C3 = __Expression { __String = "25ns"; }
}
__WaveformTable WaveformTable4 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "150ns"; }
    __C0 = __Expression { __String = "100ns"; }
    __Row DRow1 {
    }
    __Row DRow2 {
    }
}
__WaveformTable WaveformTable5 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_MSDMap;
    __T0 = __Expression { __String = "250ns"; }
    __C2 = __Expression { __String = "120ns"; }
}
__BinMap MainBinMap {
    __Bin GoodDUT = 1;
    __Bin BadDUT = 2;
    __Bin evResetBin = 0;
    __Bin evDefaultBin = 0;
}
__Bin GoodDUT {
    __Number = 1000;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin BadDUT {
    __Number = 2000;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Flow MainFlow {
    OnStart = StartFlow;
    OnLoad = OnLoadFlow;
    OnReset = evDefaultReset;
    OnPowerDown = PowerDownFlow;
    OnInitFlow = InitFlow;
    __LoopNotify = __False;
}
__SubFlow StartFlow {
    __ConcurrentTestGroup CTest_1 {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __TestID = "1000000";
        __Exec = __ConcurrentTest {
            __Entry[0] = EntryFunc0;
            __Entry[1] = EntryFunc1;
            __Entry[2] = EntryFunc2;
            __Exit[0] = ExitFunc0;
            __Exit[1] = ExitFunc1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __PortAction[0] = __Expression { __String = "ResetCounter(1)"; }
            __Section Section1 { 
                __TestGroup = UTest_0;
            } 
            __Section Section2 { 
            } 
            __Section Section3 { 
                __TestGroup = UTest_1;
            } 
            __DisplayPeriod = __True;
            __PrimaryPeriod = PatSetup1, WFT1 __T0;
            __PrimaryPeriod = MSDI_OddEven, WFT0 __T0 __C0;
            __PrimaryPeriod = PatSetup1, __InstrumentRow IRow1;
            __PrimaryPeriod = MSDI_OddEven, __InstrumentRow InstrRow1;
            __PrimaryPeriod = MSDI_OddEven, __SyncRow SyncRow1;
            __Execution { 
                __Phase = UTest_0.Block_0 1;
                __Phase = UTest_0.Block_0 3;
                __Phase = UTest_0.Block_1 1;
                __Phase = UTest_0.Block_1 3;
                __Phase = UTest_1.Block_0 1;
                __Phase = UTest_1.Block_0 3;
            }
        }
    }
    __Node GoodDUT_47 {
        __XCoord = (181,202);
        __InputPosition = 0;
        __TestID = "";
        __Exec = GoodDUT;
    }
    __Node BadDUT_48 {
        __XCoord = (45,200);
        __InputPosition = 0;
        __TestID = "";
        __Exec = BadDUT;
    }
    __TestGroup UTest_0 {
        __Exec = __Test {
            __Entry[0] = PatSetup1;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = SimpleTest;
                    MyFloat1 = __Expression { __String = "3.0"; }
                }
            }
            __Block[1] = {
                __Title = Block_1;
                __TestMethod {
                    __Name = SimpleTest2;
                    MyFloat1 = __Expression { __String = "2.0"; }
                }
            }
        }
    }
    __TestGroup UTest_1 {
        __Exec = __Test {
            __Entry[0] = MSDI_OddEven;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = SimpleTest;
                    MyFloat1 = __Expression { __String = "4.0"; }
                }
            }
        }
    }
    __TestGroup UTest_2 {
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = SimpleTest_func;
                    float1 = __Expression { __String = "5.0"; }
                }
            }
        }
    }
    __NameFormat = "{Exec}_{GCounter}";
    __StartNode = CTest_1;
    __PortConnections {
        CTest_1 __Port[0] = GoodDUT_47;
        CTest_1 __Port[1] = BadDUT_48;
    }
}
__FunctionCall EntryFunc0 {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Entry0'"; }
}
__FunctionCall EntryFunc1 {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Entry1'"; }
}
__FunctionCall EntryFunc2 {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Entry2'"; }
}
__FunctionCall ExitFunc0 {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Exit0'"; }
}
__FunctionCall ExitFunc1 {
    __Function = EntryExitFunc;
    str = __Expression { __String = "'Exit1'"; }
}
