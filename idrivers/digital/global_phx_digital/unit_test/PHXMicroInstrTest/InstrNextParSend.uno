Unison:U1.0c:S4.3;

Pattern InstrNext {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap DCS_DigMap;
Default WaveformTable DCS_WftRef;

SendRef par_send1_ref = "P0011+P0012+P0013+P0014+P0015";

$par_send
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; "DSPPat2.uno LTX"
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*;
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <SELECT 0>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 96>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*;
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000001 LLLLLLLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000010 LLLLLLHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000011 LLLLLLHH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000100 LLLLLHLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000101 LLLLLHLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000110 LLLLLHHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000111 LLLLLHHH*; <NEXT par_send1_ref>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*;
    *00000000 LLLLLLLL 00000000 LLLLHLLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHLLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHLHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHLHH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHHLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHHLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHHHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLLHHHH*; <NEXT par_send1_ref>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*;
    *00000000 LLLLLLLL 00000000 LLLHLLLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLLLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLLHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLLHH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLHLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLHLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLHHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHLHHH*; <NEXT par_send1_ref>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*;
    *00000000 LLLLLLLL 00000000 LLLHHLLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHLLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHLHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHLHH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHHLL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHHLH*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHHHL*; <NEXT par_send1_ref>
    *00000000 LLLLLLLL 00000000 LLLHHHHH*; <NEXT par_send1_ref>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 26>
$EndSA                          
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 10>
$LAST                          
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; 
 }