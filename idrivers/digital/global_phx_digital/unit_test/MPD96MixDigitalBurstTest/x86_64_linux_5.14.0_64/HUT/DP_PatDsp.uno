Unison:U0.2:S4.3;

Pattern DP_PatDsp {
Type Logic;

PinList = "DP_AllPins";
PinUsage  "DP_AllPins" = D96;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;

CaptureRef cref_DP_PinsB = "DP_PinsB";
CaptureRef cref_DP_PinsD = "DP_PinsD";


Comment = "
                 -------- -------- -----------------
                 DP_PinsA DP_PinsB DP_PinsC DP_PinsD
                 -------- -------- -----------------
                 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
                 AAAAAAAA BBBBBBBB CCCCCCCC DDDDDDDD
                 00000000 00000000 00000000 00000000
                 01234567 01234567 01234567 01234567
                 -------- -------- -----------------
                 Input    Output   Bidirect Bidirect
                 -------- -------- -----------------
                 X1       X1       X1       X1      
                 -------- -------- -----------------
";

                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *11111111 HHHHHHHH 11111111 HHHHHHHH*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *00000000 LLLLLLLL LLLLLLLL 00000000*;
                *11111111 HHHHHHHH HHHHHHHH 11111111*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *01010101 LHLHLHLH 01010101 LHLHLHLH*;
                *10101010 HLHLHLHL 10101010 HLHLHLHL*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *10101010 HLHLHLHL HLHLHLHL 10101010*;
                *01010101 LHLHLHLH LHLHLHLH 01010101*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *10000000 LLLLLLLL 01111111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *01000000 LLLLLLLL 10111111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00100000 LLLLLLLL 11011111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00010000 LLLLLLLL 11101111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00001000 LLLLLLLL 11110111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00000100 LLLLLLLL 11111011 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00000010 LLLLLLLL 11111101 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00000001 LLLLLLLL 11111110 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00000010 LLLLLLLL 11111101 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00000100 LLLLLLLL 11111011 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00001000 LLLLLLLL 11110111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00010000 LLLLLLLL 11101111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *00100000 LLLLLLLL 11011111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *01000000 LLLLLLLL 10111111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *10000000 LLLLLLLL 01111111 LLLLLLLL*; <NEXT cref_DP_PinsB, NEXT cref_DP_PinsD>
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
}
