Unison:U0.2:S4.3;

Pattern GX_Pattern1 {
Type Logic;

PinList = "PG_GX";
PinUsage  "PG_GX" = GX;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;
Default Vector  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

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
                *11111111 HHHHHHHH 11111111 HHHHHHHH*; <FAIL_SEQF, TC_OFF>
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <CLOOPA 1000>
                *00000000 LLLLLLLL LLLLLLLL 00000000*; <RESETFLAG (SEQF)>
                *11111111 HHHHHHHH HHHHHHHH 11111111*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *01010101 LHLHLHLH 01010101 LHLHLHLH*;
                *10101010 HLHLHLHL 10101010 HLHLHLHL*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *10101010 HLHLHLHL HLHLHLHL 10101010*;
                *01010101 LHLHLHLH LHLHLHLH 01010101*; <RPT MatchPipeline>
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *10000000 HLLLLLLL 01111111 LHHHHHHH*; <CENDLOOPA SEQF>
                *01000000 LHLLLLLL 10111111 HLHHHHHH*; <FAIL_ON, TC_ON>
                *00100000 LLHLLLLL 11011111 HHLHHHHH*;
                *00010000 LLLHLLLL 11101111 HHHLHHHH*; <FAIL_SEQF, TC_OFF>
   $MatchLabel  *00001000 LLLLHLLL 11110111 HHHHLHHH*;
                *00000100 LLLLLHLL 11111011 HHHHHLHH*; <RESETFLAG (SEQF)>
                *00000010 LLLLLLHL 11111101 HHHHHHLH*;
                *00000001 LLLLLLLH 11111110 HHHHHHHL*;
                *00000010 LLLLLLHL 11111101 HHHHHHLH*;
                *00000100 LLLLLHLL 11111011 HHHHHLHH*;
                *00001000 LLLLHLLL 11110111 HHHHLHHH*; <RPT MatchPipeline >
                *00010000 LLLHLLLL 11101111 HHHLHHHH*;
                *00100000 LLHLLLLL 11011111 HHLHHHHH*; <COND SEQF>
                *01000000 LHLLLLLL 10111111 HLHHHHHH*; <CJMP MatchLabel>
                *10000000 HLLLLLLL 01111111 LHHHHHHH*; <FAIL_ON, TC_ON>
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT SendPipeline>
                *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
}
