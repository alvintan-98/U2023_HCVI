Unison:U0.2:S4.3;

Pattern GX_MultiSeg__Pattern1 {
Type Logic;

PinList = "DP_PinsC+DP_PinsD";
PinUsage  "DP_PinsC+DP_PinsD" = GX;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;
Default Vector  *00000000 LLLLLLLL*;

Comment = "
                 -----------------
                 DP_PinsC DP_PinsD
                 -----------------
                 PPPPPPPP PPPPPPPP
                 CCCCCCCC DDDDDDDD
                 00000000 00000000
                 01234567 01234567
                 -----------------
                 Input    Output  
                 -----------------
                 X1       X1      
                 -----------------
";

                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *11111111 HHHHHHHH*;
                *11111111 HHHHHHHH*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *00000000 LLLLLLLL*;
                *00000000 LLLLLLLL*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *01010101 LHLHLHLH*;
                *10101010 HLHLHLHL*;
                *10101010 HLHLHLHL*;
                *01010101 LHLHLHLH*;
                *01111111 LHHHHHHH*; <LOOPA 100>
                *10111111 HLHHHHHH*;
                *11011111 HHLHHHHH*;
                *11101111 HHHLHHHH*;
                *11110111 HHHHLHHH*;
                *11111011 HHHHHLHH*;
                *11111101 HHHHHHLH*;
                *11111110 HHHHHHHL*;
                *11111101 HHHHHHLH*;
                *11111011 HHHHHLHH*;
                *11110111 HHHHLHHH*;
                *11101111 HHHLHHHH*;
                *11011111 HHLHHHHH*;
                *10111111 HLHHHHHH*; <ENDLOOPA>
                *01111111 LHHHHHHH*;
                *00000000 LLLLLLLL*;
                *11111111 HHHHHHHH*;
                *00000000 LLLLLLLL*;
}
