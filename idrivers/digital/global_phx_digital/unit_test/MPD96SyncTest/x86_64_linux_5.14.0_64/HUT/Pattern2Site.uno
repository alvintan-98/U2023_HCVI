Unison:U0.2:S4.3;

Pattern Pattern2Site {
Type Logic;
PinList = "MP000+P000";
DataRatio 8 = "MP000";
DataRatio 1 = "P000";
PinUsage "MP000" = MP;
PinUsage "P000" = D96;
Bus BusA { Pins = "MP000"; }
AliasMap LTXC_MPMap;
Default WaveformTable W0;

SyncRef { SR01, SR02, SR03, SR04, SR05, SR06, SR07, SR08, SR09, SR10, SR11 }

$Pat1st
*00000000 0*; <RPT 450>
*00000000 0*; [TRIG,TRIG,,,,,,,,,]
*00000000 0*; <RPT 5500>
*00000000 0*; [,,,,,,,,,TRIG,TRIG]
*00000000 0*;
*00000000 0*;
$Pat1sp
*00000000 0*;
$Pat2st
*00000000 0*; <RPT 450>
*00000000 0*; [,,TRIG,TRIG,,,,,,,]
*00000000 0*; <RPT 5500>
*00000000 0*; [,,,,,,,TRIG,TRIG,,]
*00000000 0*;
*00000000 0*;
$Pat2sp
*00000000 0*;
}
