Unison:U0.2:S4.3;

Pattern PatternPinToDsp2S {
Type Logic;
PinList = "PinGroupSyncSrc";
PinUsage "PinGroupSyncSrc" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

$Pat1
    *00*;
    *00*; <RPT 10>
    *10*;
    *00*; <RPT 9>
    *01*;
    *00*; <RPT 5000>
$EndSA
    *00*; <RPT 10>
$LAST
    *00*;
}
