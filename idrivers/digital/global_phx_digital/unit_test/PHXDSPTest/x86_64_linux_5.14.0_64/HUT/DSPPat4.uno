Unison:U0.2:S4.3;

Pattern DSPPat4 {
Type Logic;
PinList = "DataPins";
PinUsage "DataPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

SendRef serial_send1_ref = "P0005+P0006+P0007+P0008+P0009";
CaptureRef serial_capture1_ref = "P0021+P0022+P0023+P0024+P0025";

$DSPPat4
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "DSPPat4.uno LTX"
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <SELECT 0>
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <RPT SendPipeline>
    *1111111111111111HHHHHHHHHHHHHHHH*; <LOOPA 2341>
    *0000000000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, NEXT serial_capture1_ref,RPT 48>
    *1111111111111111HHHHHHHHHHHHHHHH*;
    *0000000000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, RPT 72> "72 = 8*9"
    *0000010000000000LLLLLLLLLLLLLLLL*; <NEXT serial_send1_ref, NEXT serial_capture1_ref, RPT 8>
    *1111111111111111HHHHHHHHHHHHHHHH*;
    *1111111111111111HHHHHHHHHHHHHHHH*; <ENDLOOPA>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}
