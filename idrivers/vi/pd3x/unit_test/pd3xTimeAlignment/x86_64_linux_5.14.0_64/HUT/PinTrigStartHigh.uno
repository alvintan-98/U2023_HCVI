Unison:U1.0c:S5.3;

Pattern PinTrigStartHigh {
Type Logic;
PinList = "P00+D01";
PinUsage "P00+D01" = GX;
AliasMap AliasMap1;
Default WaveformTable W0;

$PinTrigStartHigh
    *00*; "PinTrigStartHigh.evo LTX"
    *00*; <RPT 100>
    *10*;
    *00*; <RPT 89>
    *01*;
    *01*; <RPT 2>
    *0x*;
    *0x*; <RPT 1000>
$EndSA
    *0x*; 
}
