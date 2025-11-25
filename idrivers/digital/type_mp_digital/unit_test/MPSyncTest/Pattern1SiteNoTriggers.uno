Unison:U0.2:S4.3;

Pattern Pattern1SiteNoTriggers {
Type Logic;
PinList = "PinGroupSyncSrc";
DataRatio 8 = "PinGroupSyncSrc";
PinUsage "PinGroupSyncSrc" = MP;
Bus BusA { Pins = "PinGroupSyncSrc"; }
AliasMap LTXC_MPMap;
Default WaveformTable W0;

$Pat1
*00000000 00000000* ; <RPT 450>
*00000000 00000000* ;  "NOP"
*00000000 00000000* ; <RPT 290>
*00000000 00000000* ;  "NOP"
*00000000 00000000* ;  "NOP"
$EndSA
*00000000 00000000* ; 
$LAST
*00000000 00000000* ; 
}
