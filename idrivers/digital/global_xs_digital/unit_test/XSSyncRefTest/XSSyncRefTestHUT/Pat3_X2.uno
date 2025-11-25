Unison:U1.0c:S5.3;
Pattern Pat3_X2 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "ClkTrigPins"; 
PinUsage "ClkTrigPins" = FX;
DataRatio 2 = "ClkTrigPins";
Default WaveformTable wft1;

*0000 0000 0000 0000*; <RESETFLAG(GF)>
*0000 0000 0000 0000*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*0000 0000 0000 0000*; <COND !GF>
*0000 0000 0000 0000*;
*0000 0000 0000 0000*; <CJMP .>
*0000 0000 0000 0000*; <STOP_IDLE>
}
