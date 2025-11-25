Unison:U0.2:S4.3;

Pattern Pattern2SiteNoTriggers {
Type Logic;
PinList = "MP000+P000";
DataRatio 8 = "MP000";
DataRatio 1 = "P000";
PinUsage "MP000" = MP;
PinUsage "P000" = D96;
Bus BusA { Pins = "MP000"; }
AliasMap LTXC_MPMap;
Default WaveformTable W0;

$Pat1
*00000000 0*; <RPT 450>
*00000000 0*; //NOP
*00000000 0*; <RPT 5500>
*00000000 0*; //NOP
*00000000 0*; //NOP
$EndSA
*00000000 0*;
$LAST
*00000000 0*;
}
