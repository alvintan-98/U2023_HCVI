Unison:U1.0c:S5.3;
Pattern Pat1_X2 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "ClkTrigPins"; 
PinUsage "ClkTrigPins" = FX;
DataRatio 2 = "ClkTrigPins";
Default WaveformTable wft1;

$lb1 // flat line clock pins. Trigger on trigger pins.
*0000 0000 0000 0000*; <RESETFLAG(GF)>
*0000 0000 0000 0000*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*0000 0000 0000 0000*; <COND !GF>
*0010 0010 0010 0010*;
*0000 0000 0000 0000*; <CJMP .>
*0000 0000 0000 0000*; <STOP_IDLE>

$lb2 // toggling clock pins. Trigger on trigger pins.
*1100 1100 1100 1100*; <RESETFLAG(GF)>
*1100 1100 1100 1100*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*1100 1100 1100 1100*; <COND !GF>
*1110 1110 1110 1110*;
*1100 1100 1100 1100*; <CJMP .>
*1100 1100 1100 1100*; <STOP_IDLE>
}
