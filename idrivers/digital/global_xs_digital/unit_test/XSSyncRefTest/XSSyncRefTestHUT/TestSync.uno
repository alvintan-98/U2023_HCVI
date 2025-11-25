Unison:U1.0c:S5.3;
Pattern TestSync {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "ClkTrigPins"; 
PinUsage "ClkTrigPins" = FX;
DataRatio 2 = "ClkTrigPins";
Default WaveformTable wft1;

SyncRef { thovisr0 }

*0000 0000 0000 0000*; <RPT 5>
*0000 0000 0000 0000*; [RESYNC]
*0000 0000 0000 0000*;
*0000 0000 0000 0000*; <RESETFLAG(GF)>
*0000 0000 0000 0000*; <COND !GF>
*0000 0000 0000 0000*; [TRIG]
*0000 0000 0000 0000*;
*0000 0000 0000 0000*; <CJMP .>
*0000 0000 0000 0000*;
*0000 0000 0000 0000*; <STOP_IDLE>
}
