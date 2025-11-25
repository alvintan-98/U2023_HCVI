Unison:U1.0c:S5.3;

Pattern PatTrigStartHigh {
Type Logic;
PinList = "D02";
PinUsage "D02" = GX;
AliasMap AliasMap1;
Default WaveformTable W0;

SyncRef { SyncRowPat1 }

$PatTrigStartHigh
    *0*; "PatTrigStartHigh.evo LTX"
    *0*; <RPT 100>
    *0*; [ TRIG  ]
    *0*; <RPT 90>
    *1*;
    *1*; <RPT 2>
    *x*;
    *x*; <RPT 1000>
$EndSA
    *x*; 
}
