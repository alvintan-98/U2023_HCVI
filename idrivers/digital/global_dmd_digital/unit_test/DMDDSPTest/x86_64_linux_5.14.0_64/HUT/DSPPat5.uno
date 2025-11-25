Unison:U1.0c:S5.3;
Pattern DSPPat5 {
Type Logic;
PinList = "DataPins";
PinUsage "DataPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

SendRef serial_send_ref = "P0005";


$send_only
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; "DSPPat5.uno LTX" 
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; <SELECT 0>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; <RPT SendPipeline>
*1111 1111 1111 1111 HHHH HHHH HHHH HHHH*;
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref> "0" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref> "1" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref> "2" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref> "3" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref> "4" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref> "5" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref> "6" 
*0000 0000 0000 0000 LLLL LLLL LLLL LLLL*; <NEXT serial_send_ref,RPT 5>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref>
*0000 0000 0000 0000 LLLL LHLL LLLL LLLL*; <NEXT serial_send_ref> "7" 
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 26>
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;
}
