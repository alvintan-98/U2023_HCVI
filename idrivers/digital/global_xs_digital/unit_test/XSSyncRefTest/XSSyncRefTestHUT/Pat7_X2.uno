Unison:U1.0c:S5.3;
Pattern Pat7_X2 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "FirstPins"; 
PinUsage "FirstPins" = FX;
DataRatio 2 = "FirstPins";
Default WaveformTable wft1;

SyncRef { SyncRefPat }

*00 00 00 00*;
*00 00 00 00*; [RESYNC]
*00 00 00 00*; <RPT 200>
*00 00 00 00*; [TRIG]
*00 00 00 00*;
*00 00 00 00*; <RPT 200>
*10 10 10 10*;
*00 00 00 00*;
*00 00 00 00*; <RPT 200>
*00 00 00 00*; [TRIG]
*00 00 00 00*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
*00 00 00 00*;
}
