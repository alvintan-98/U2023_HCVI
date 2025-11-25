Unison:U1.0c:S5.3;

Pattern PatTrigStartLow {
Type Logic;
PinList = "D02";
PinUsage "D02" = GX;
AliasMap AliasMap1;
Default WaveformTable W0;

SyncRef { SyncRowPat1 }

$PatTrigStartLow
    *0*; "PatTrigStartLow.evo LTX"
    *0*; <RPT 100>
    *0*; [ TRIG  ]
    *0*; <RPT 92>
    *1*;
    *1*; <RPT 2>
    *x*;
    *x*; <RPT 1000>
$EndSA
    *x*; 
}

