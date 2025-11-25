Unison:U1.0c:S5.3;
Pattern DSPPat9 {
Type Logic;
PinList = "DataPins";
PinUsage "DataPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

CaptureRef serial_capture_ref = "P0005";


$capture_only
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; "DSPPat9.uno LTX" 
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; <SELECT 0>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*; <RPT SendPipeline>
*1111 1111 1111 1111 HHHH HHHH HHHH HHHH*; 
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref> "0" 
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref> "1" 
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref> "2" 
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0L00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0L00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref> "3" 
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref> "4" 
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref> "5" 
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref> "6" 
*0000 0H00 0000 0000 LLLL L0LL LLLL LLLL*; <NEXT serial_capture_ref,RPT 5>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref>
*0000 0H00 0000 0000 LLLL L1LL LLLL LLLL*; <NEXT serial_capture_ref> "7" 
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 26>
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 10>
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;
}
