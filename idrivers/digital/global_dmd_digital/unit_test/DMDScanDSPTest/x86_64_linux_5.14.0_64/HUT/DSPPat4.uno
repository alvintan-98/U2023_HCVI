Unison:U0.2:S4.3;

Pattern DSPPat4 {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMap1;
Default WaveformTable W0;

SendRef serial_send1_ref = "P05+P06+P07+P08+P09";
CaptureRef serial_capture1_ref = "P21+P22+P23+P24+P25";

$DSPPat4
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "DSPPat4.uno LTX"
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <SELECT 0>
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <RPT 96>
    *1111111111111111HHHHHHHHHHHHHHHH*;
    *0000000000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, NEXT serial_capture1_ref,RPT 48>
    *1111111111111111HHHHHHHHHHHHHHHH*;
    *0000000000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, RPT 72> 
    *0000010000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, NEXT serial_capture1_ref, RPT 8>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}
