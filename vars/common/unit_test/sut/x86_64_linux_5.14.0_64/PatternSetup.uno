Unison:SyntaxRevision1909.3;

__Param swid {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 1.25"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 1.25"; __Type = s; }
    }
}
__PinType null_pt {
    __Type = NullPin;
}
__PinType diag_pt {
    __Type = DigitalPin;
}
__AdapterBoard OneToOne {
    __Pin { __Name = A00; __XCoord = (480,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; }
    }
    __Pin { __Name = A01; __XCoord = (600,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; }
    }
    __Pin { __Name = A02; __XCoord = (720,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; }
    }
    __Pin { __Name = A03; __XCoord = (840,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; }
    }
    __Pin { __Name = A04; __XCoord = (960,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; }
    }
    __Pin { __Name = A05; __XCoord = (1080,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; }
    }
    __Pin { __Name = A06; __XCoord = (1200,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; }
    }
    __Pin { __Name = A07; __XCoord = (1320,0); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; }
    }
    __Pin { __Name = A08; __XCoord = (480,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; }
    }
    __Pin { __Name = A09; __XCoord = (600,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; }
    }
    __Pin { __Name = A10; __XCoord = (720,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; }
    }
    __Pin { __Name = A11; __XCoord = (840,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; }
    }
    __Pin { __Name = A12; __XCoord = (960,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; }
    }
    __Pin { __Name = A13; __XCoord = (1080,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot15.DP_13; __SlotChannel[2] = Slot16.DP_13; }
    }
    __Pin { __Name = A14; __XCoord = (1200,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; }
    }
    __Pin { __Name = A15; __XCoord = (1320,120); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; }
    }
    __Pin { __Name = B00; __XCoord = (480,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; }
    }
    __Pin { __Name = B01; __XCoord = (600,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; }
    }
    __Pin { __Name = B02; __XCoord = (720,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; }
    }
    __Pin { __Name = B03; __XCoord = (840,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; }
    }
    __Pin { __Name = B04; __XCoord = (960,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; }
    }
    __Pin { __Name = B05; __XCoord = (1080,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; }
    }
    __Pin { __Name = B06; __XCoord = (1200,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; }
    }
    __Pin { __Name = B07; __XCoord = (1320,240); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; }
    }
    __Pin { __Name = B08; __XCoord = (480,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; }
    }
    __Pin { __Name = B09; __XCoord = (600,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; }
    }
    __Pin { __Name = B10; __XCoord = (720,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; }
    }
    __Pin { __Name = B11; __XCoord = (840,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; }
    }
    __Pin { __Name = B12; __XCoord = (960,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; }
    }
    __Pin { __Name = B13; __XCoord = (1080,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; }
    }
    __Pin { __Name = B14; __XCoord = (1200,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; }
    }
    __Pin { __Name = B15; __XCoord = (1320,360); __Shape = 16; __PinType = diag_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; }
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
__PinGroup PBUS {
    __Group = __Expression { __String = " A06+A07+A14+A15"; }
}
__PinGroup ABeven {
    __Group = __Expression { __String = " A00+A02+A04+A06+A08+A10+A12+A14"; }
}
__PinGroup ABodd {
    __Group = __Expression { __String = " A01+A03+A05+A07+A09+A11+A13+A15"; }
}
__PinGroup SRzBus {
    __Group = __Expression { __String = " A00+A08"; }
}
__PinGroup SRoBus {
    __Group = __Expression { __String = " A01+A09"; }
}
__PinGroup DRzBus {
    __Group = __Expression { __String = " A02+A10"; }
}
__PinGroup DRoBus {
    __Group = __Expression { __String = " A03+A11"; }
}
__PinGroup CRzBus {
    __Group = __Expression { __String = " A04+A12"; }
}
__PinGroup CRoBus {
    __Group = __Expression { __String = " A05+A13"; }
}
__PinGroup AllEven {
    __Group = __Expression { __String = " ABeven"; }
}
__PinGroup AllOdd {
    __Group = __Expression { __String = " ABodd"; }
}
__PinGroup P10_11 {
    __Group = __Expression { __String = " A10+A11"; }
}
__OperatorVariable TPins {
    __Comment = "";
    __Expression = __Expression { __String = "AllPins"; }
    __UserMode = Production;
}
__OperatorVariable DoFoc {
    __Comment = "";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__Spec time_specs {
    __Category[0] = Fmt_10MHz;
    __Category[1] = Fmt_1Mhz;
    __Param[0] = t_freq;
    __Param[1] = ticks;
    __Param[2] = std_per;
    __Param[3] = off_time;
    __Param[4] = anrz_on;
    __Param[5] = zt1;
    __Param[6] = zt2;
    __Param[7] = zt5;
    __Param[8] = st1;
    __Param[9] = st2;
    __Param[10] = st3;
    __Param[11] = st5;
    __Param[12] = nt1;
    __Param[13] = nt2;
    __Param[14] = nt5;
    __Param[15] = mt1;
    __Param[16] = mt2;
    __Param[17] = mt5;
    __Param[18] = cdel;
    __Param[19] = swid;
    __Param[20] = dwid;
    __Param[21] = cwid;
    __Param[22] = pwid;
    __Param[23] = xxxx;
    __Param[24] = yyyy;
}
__Param t_freq {
    __Type = Hz;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "10MHz"; __Type = Hz; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "2MHz"; __Type = Hz; }
    }
}
__Param ticks {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "1 / (t_freq * 10)"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "1 / (t_freq * 10)"; __Type = s; }
    }
}
__Param std_per {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 10"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 10"; __Type = s; }
    }
}
__Param off_time {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param anrz_on {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param zt1 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param st1 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 3"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 3"; __Type = s; }
    }
}
__Param zt2 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 7"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 7"; __Type = s; }
    }
}
__Param st2 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 5"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 5"; __Type = s; }
    }
}
__Param zt5 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 3"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 3"; __Type = s; }
    }
}
__Param st5 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 4"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 4"; __Type = s; }
    }
}
__Param st3 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param nt1 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param nt2 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param nt5 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 8"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 8"; __Type = s; }
    }
}
__Param mt1 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 2"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 2"; __Type = s; }
    }
}
__Param mt2 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 2"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 2"; __Type = s; }
    }
}
__Param mt5 {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks"; __Type = s; }
    }
}
__Param cdel {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks / 2"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks / 2"; __Type = s; }
    }
}
__Param dwid {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 0.625"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 0.625"; __Type = s; }
    }
}
__Param cwid {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 2.5"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 2.5"; __Type = s; }
    }
}
__Param pwid {
    __Type = s;
    __Spec = time_specs;
    Fmt_10MHz {
        Typ = __Expression { __String = "ticks * 5"; __Type = s; }
    }
    Fmt_1Mhz {
        Typ = __Expression { __String = "ticks * 5"; __Type = s; }
    }
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
