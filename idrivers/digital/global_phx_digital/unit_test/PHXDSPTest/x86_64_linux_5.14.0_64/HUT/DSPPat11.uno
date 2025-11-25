Unison:U0.2:S4.3;

Pattern DSPpat11 {
Type Logic;
PinList = "Hd3";
PinUsage "Hd3" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;
CaptureRef TimeMeasSerCapt1 = "P0021";
CaptureRef TimeMeasSerCapt2 = "P0105";

$DSPpat11
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "DSPpat11.uno LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *0000000000000000000LLLLLLLLLLLLLLLLLLL*; <RPT 8000000, NEXT TimeMeasSerCapt1, NEXT TimeMeasSerCapt2>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}

