Unison:U1.0c:S5.3;
Pattern Pat1_X1 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "ClkTrigPins"; 
PinUsage "ClkTrigPins" = FX;
Default WaveformTable wft1;

$lb1 // flat line clock pins. Trigger on trigger pins.
*00 00 00 00*; <RESETFLAG(GF)>
*00 00 00 00*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*00 00 00 00*; <COND !GF>
*01 01 01 01*;
*00 00 00 00*; <CJMP .>
*00 00 00 00*; <STOP_IDLE>

$lb2 // toggling clock pins. Trigger on trigger pins
*10 10 10 10*; <RESETFLAG(GF)>
*10 10 10 10*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*10 10 10 10*; <COND !GF>
*11 11 11 11*;
*10 10 10 10*; <CJMP .>
*10 10 10 10*; <STOP_IDLE>
}
