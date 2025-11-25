Unison:U0.2:S4.3;

Pattern DSPpat10 {
Type Logic;
PinList = "Hd3";
PinUsage "Hd3" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

CaptureRef TimeMeasParCapt1 = "AllPins";
CaptureRef TimeMeasParCapt2 = "P0103+P0104";
CaptureRef TimeMeasParCapt3 = "P0029+P0030";

$DSPpat10
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "DSPpat10.uno LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *0000000000000000000LLLLLLLLLLLLLLLLLLL*; <RPT 1000000, NEXT TimeMeasParCapt1, NEXT TimeMeasParCapt2>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}

