Unison:U0.2:S4.3;

Pattern Pattern1Site {
Type Logic;
PinList = "MP000+P030";
DataRatio 8 = "MP000";
DataRatio 1 = "P030";
PinUsage "MP000" = MP;
PinUsage "P030" = D96;
Bus BusA { Pins = "MP000"; }
AliasMap LTXC_MPMap;
Default WaveformTable W0;

SyncRef { SR01, SR02, SR03, SR04, SR05, SR06, SR07, SR08, SR09 }

$Pat1
*00000000 0*; <RPT 450>
*00000000 0*; [TRIG,,,,,,,,]
*00000000 0*; <RPT 5500>
*00000000 0*; [,,,,,,,,TRIG]
*00000000 0*; //NOP
$EndSA
*00000000 0*;
$LAST
*00000000 0*;
}
