Unison:U0.2:S4.3;

Pattern PatternD96_PatTrig_D96PatToMany {
Type Logic;
PinList = "TwoD96Pins";
PinUsage "TwoD96Pins" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowD96PatToMany1, SyncRowD96PatToMany2 }

$Pat1
    *00*;
    *00*; <RPT 10>
    *00*; [TRIG,]
    *00*; <RPT 9>
    *00*; [,TRIG]
    *00*; <RPT 5000>
$EndSA
    *00*; <RPT 10>
$LAST
    *00*;
}
