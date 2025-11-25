Unison:U0.2:S4.3;

Pattern DSPPat6 {
Type Logic;
PinList = "DataPins";
PinUsage "DataPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

SendRef serial_send_ref = "P0005";
CaptureRef serial_capture_ref = "P0005";

$send_and_capture_L
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <SELECT 0>
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <RPT SendPipeline>
    *1111111111111111HHHHHHHHHHHHHHHH*;
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref, RPT 5> 
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref> 
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref>
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref> "0"
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref, RPT 5> 
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref>
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref>
    *0000000000000000LLLLLXLLLLLLLLLL*; <NEXT serial_send_ref> "1"
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000L0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "2"
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000L0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000L0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "3"
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "4"
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> 
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "5"
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "6"
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref, RPT 5> 
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_send_ref, NEXT serial_capture_ref> "7"
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_capture_ref, RPT 5> 
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_capture_ref>
    *00000L0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_capture_ref>
    *00000L0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_capture_ref> "2"
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_capture_ref, RPT 5> 
    *00000H0000000000LLLLL0LLLLLLLLLL*; <NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_capture_ref>
    *00000H0000000000LLLLL1LLLLLLLLLL*; <NEXT serial_capture_ref> "3"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}
