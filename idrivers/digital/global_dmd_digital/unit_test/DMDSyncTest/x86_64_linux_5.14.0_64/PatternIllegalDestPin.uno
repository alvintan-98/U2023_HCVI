Unison:U0.2:S4.3;

Pattern PatternIllegalDestPin {
Type Logic;
PinList = "P009";
PinUsage "P009" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowIllegalDestPin }

$Pat1
    *0*;
    *0*; <RPT 10>
    *0*; [TRIG]
    *0*; <RPT 12>
    *0*; [TRIG]
    *0*; <RPT 5000>
$EndSA
    *0*; <RPT 10>
$LAST
    *0*;
}
