Unison:U0.2:S4.3;

Pattern PatternPatToDsp2S {
Type Logic;
PinList = "PinGroupSyncSrc";
PinUsage "PinGroupSyncSrc" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowDspPat1, SyncRowDspPat2 }

$Pat1
    *00*;
    *00*; <RPT 10>
    *00*; [TRIG,]
    *00*; <RPT 12>
    *00*; [,TRIG]
    *00*; <RPT 5000>
$EndSA
    *00*; <RPT 10>
$LAST
    *00*;
}
