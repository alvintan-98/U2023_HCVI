Unison:U1.0c:S4.3;

Pattern InstrNextSerialCapt {

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap DCS_DigMap;
Default WaveformTable DCS_WftRef;

CaptureRef serial_capture_ref = "P0005";

$serial_capture
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; 
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*;
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <SELECT 0>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 96>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*; 
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "0" 
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "1" 
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "2" 
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000L00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000L00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "3" 
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "4" 
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "5" 
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "6" 
    *00000H00 LLLLL0LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref,RPT 5>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref>
    *00000H00 LLLLL1LL 00000000 LLLLLLLL*; <NEXT serial_capture_ref> "7" 
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 26>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 10>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; 

 

 }