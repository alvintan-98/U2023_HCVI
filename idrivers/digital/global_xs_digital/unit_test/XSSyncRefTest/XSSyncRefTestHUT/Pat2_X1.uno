Unison:U1.0c:S5.3;
Pattern Pat2_X1 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "ClkTrigPins"; 
PinUsage "ClkTrigPins" = FX;
Default WaveformTable wft1;

SyncRef { SyncRefPat }

*00 00 00 00*; [RESYNC]
*00 00 00 00*; <RESETFLAG(GF)>
*00 00 00 00*; <RPT 51> // allow clear of the GF to propagate to the pin cards
*00 00 00 00*; <COND !GF>
*00 00 00 00*; [TRIG]
*00 00 00 00*; <CJMP .>
*00 00 00 00*; <STOP_IDLE>
}
