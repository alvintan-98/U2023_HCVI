Unison:U0.2:S4.3;

Pattern InstrNextParCapt {

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap DCS_DigMap;
Default WaveformTable DCS_WftRef;

CaptureRef ParCapt = "P0027+P0028+P0029+P0030+P0031";

$par_capture
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; 
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 31>
    *00000000 LLLLLLLL 00000000 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00010001 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00000010 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00010011 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00000100 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00010101 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00000110 LLLLLLLL*; <NEXT ParCapt>
    *00000000 LLLLLLLL 00010111 LLLLLLLL*; <NEXT ParCapt>
    *10001000 HLLLHLLL 10001000 HLLLHLLL*; <NEXT ParCapt>
    *10011001 HLLHHLLH 10011001 HLLHHLLH*; <NEXT ParCapt>
    *10101010 HLHLHLHL 10101010 HLHLHLHL*; <NEXT ParCapt>
    *10111011 HLHHHLHH 10111011 HLHHHLHH*; <NEXT ParCapt>
    *11001100 HHLLHHLL 11001100 HHLLHHLL*; <NEXT ParCapt>
    *11011101 HHLHHHLH 11011101 HHLHHHLH*; <NEXT ParCapt>
    *11101110 HHHLHHHL 11101110 HHHLHHHL*; <NEXT ParCapt>
    *11111111 HHHHHHHH 11111111 HHHHHHHH*; <NEXT ParCapt>
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 26>
        
    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*; <RPT 10>

    *xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx*;
}

