Unison:U0.2:S4.3;

Pattern PatternPinPatToDsp {
Type Logic;
PinList = "P030";
PinUsage "P030" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowDspPat }

$Pat1
    *0*;
    *0*; <RPT 10>
    *1*;
    *0*; <RPT 12>
    *0*; [TRIG]
    *0*; <RPT 5000>
$EndSA
    *0*; <RPT 10>
$LAST
    *0*;
}
