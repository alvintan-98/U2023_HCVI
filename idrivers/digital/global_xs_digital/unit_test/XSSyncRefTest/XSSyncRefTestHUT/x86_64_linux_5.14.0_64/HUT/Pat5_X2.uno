Unison:U1.0c:S5.3;
Pattern Pat5_X2 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "FirstPins"; 
PinUsage "FirstPins" = FX;
DataRatio 2 = "FirstPins";
Default WaveformTable wft1;

SyncRef { SyncRefPat }

*00 00 00 00*;
*00 00 00 00*; [RESYNC]
*00 00 00 00*;
*00 00 00 00*; [TRIG]
*00 00 00 00*;
*00 00 00 00*;
*00 00 00 00*;
*00 00 00 00*;
*00 00 00 00*;
}
