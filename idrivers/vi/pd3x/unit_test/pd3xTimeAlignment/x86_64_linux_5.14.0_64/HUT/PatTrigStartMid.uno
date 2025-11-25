Unison:U1.0c:S5.3;

Pattern PatTrigStartMid {
Type Logic;
PinList = "D02";
PinUsage "D02" = GX;
AliasMap AliasMap1;
Default WaveformTable W0;

SyncRef { SyncRowPat1 }

$PatTrigStartMid
    *0*; "PatTrigStartMid.evo LTX"
    *0*; <RPT 100>
    *0*; [ TRIG  ]
    *0*; <RPT 87>
    *1*;
    *1*; <RPT 2>
    *x*;
    *x*; <RPT 1000>
$EndSA
    *x*; 
}
