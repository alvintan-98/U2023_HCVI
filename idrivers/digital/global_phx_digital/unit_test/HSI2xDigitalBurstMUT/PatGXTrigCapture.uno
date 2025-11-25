Unison:SyntaxRevision1909.18;

Pattern PatGXTrigCapture {
    Comment = "";
    Type Logic;
    PinList = "LSPins+P_TRIG";
    PinUsage "LSPins+P_TRIG" = GX;
    PinUsage "LSPins+P_TRIG" = D96;
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;
    CaptureRef LSCapt = "CapturePins";
    SyncRef { GXPatTrig }

    *XXXXX XXXXX 0*;
    *XXXXX XXXXX 0*; 
    *XXXXX XXXXX 0*;
    *XXXXX XXXXX 1*; [TRIG]

    *LLLLX XXXXX 1*; <RPT 512, NEXT LSCapt> // 512 cycles from GX perspective (80ns), 16384 cycles from HSI2x (2.5ns) or 32x faster

    *XXXXX XXXXX 0*; <RPT 31> 
    *XXXXX XXXXX 0*;
}

