Unison:U0.2:S4.3;

Pattern PatternD96_PatTrig_D96PinToManyD96PatToMany {
Type Logic;
PinList = "FourD96Pins";
PinUsage "FourD96Pins" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowD96PatToMany1, SyncRowD96PatToMany2 }

$Pat1
    *0000*;
    *0000*; <RPT 10>
    *0000*; [TRIG,]
    *0000*; <RPT 9>
    *0000*; [,TRIG]
    *0000*; <RPT 5000>
$EndSA
    *0000*; <RPT 10>
$LAST
    *0000*;
}
