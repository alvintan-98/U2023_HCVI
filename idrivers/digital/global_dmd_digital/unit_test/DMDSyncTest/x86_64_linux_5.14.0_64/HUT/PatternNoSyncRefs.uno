Unison:U0.2:S4.3;

Pattern PatternNoSyncRefs {
Type Logic;
PinList = "PinGroupSyncSrc";
PinUsage "PinGroupSyncSrc" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

$Pat1
    *00*;
    *00*; <RPT 10>
    *00*;
    *00*; <RPT 9>
    *00*;
    *00*; <RPT 5000>
$EndSA
    *00*; <RPT 10>
$LAST
    *00*;
}
