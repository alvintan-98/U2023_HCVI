Unison:U1.0c:S5.3;
Pattern Pat7_X1 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "FirstPins"; 
PinUsage "FirstPins" = FX;
Default WaveformTable wft1;

SyncRef { SyncRefPat }

*0 0 0 0*;
*0 0 0 0*; [RESYNC]
*0 0 0 0*; <RPT 200>
*0 0 0 0*; [TRIG]
*0 0 0 0*;
*0 0 0 0*; <RPT 200>
*1 1 1 1*;
*0 0 0 0*;
*0 0 0 0*; <RPT 200>
*0 0 0 0*; [TRIG]
*0 0 0 0*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
*0 0 0 0*;
}
