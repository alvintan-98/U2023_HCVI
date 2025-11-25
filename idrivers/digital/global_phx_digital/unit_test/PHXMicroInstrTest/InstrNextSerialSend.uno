Unison:U1.0c:S5.3;
Pattern InstrNextSerialSend {

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap DCS_DigMap;
Default WaveformTable DCS_WftRef;


SendRef serial_send_ref = "P0005";


$serial_send
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; 
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*;
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <SELECT 0>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 96>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*;
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "0" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "1" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "2" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "3" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "4" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "5" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "6" 
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT serial_send_ref,RPT 5>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref>
    *00000000 LLLLLHLL 00000000 LLLLLLLL*; <NEXT serial_send_ref> "7" 
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 26>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 10>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*;    
}
