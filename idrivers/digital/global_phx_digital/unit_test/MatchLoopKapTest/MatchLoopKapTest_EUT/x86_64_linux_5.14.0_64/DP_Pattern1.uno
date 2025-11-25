Unison:U0.2:S4.3;

Pattern DP_Pattern1 {
Type Logic;

PinList = "PG_DPIN";
PinUsage  "PG_DPIN" = D96;

AliasMap LTXC_SplitCells;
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

                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *11111111 HHHHHHHH 11111111 HHHHHHHH*; <FAIL_SEQF, TC_OFF>
                *00000000 LLLLLLLL 00000000 LLLLLLLL*; <CLOOPA 1000>
                *00000000 LLLLLLLL LLLLLLLL 00000000*; <RESETFLAG (SEQF)>
                *11111111 HHHHHHHH HHHHHHHH 11111111*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*; <SetFlag (F1)>
                *01010101 LHLHLHLH 01010101 LHLHLHLH*; <CLOOPB 500>
                *10101010 HLHLHLHL 10101010 HLHLHLHL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *10101010 HLHLHLHL HLHLHLHL 10101010*; <CENDLOOPB F1>
                *01010101 LHLHLHLH LHLHLHLH 01010101*; <RPT MatchPipeline>
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *10000000 HLLLLLLL 01111111 LHHHHHHH*; <CENDLOOPA SEQF>
                *01000000 LHLLLLLL 10111111 HLHHHHHH*; <FAIL_ON, TC_ON>
                *00100000 LLHLLLLL 11011111 HHLHHHHH*;
                *00010000 LLLHLLLL 11101111 HHHLHHHH*; <FAIL_SEQF, TC_OFF>
   $MatchLabel  *00001000 LLLLHLLL 11110111 HHHHLHHH*;
                *00000100 LLLLLHLL 11111011 HHHHHLHH*; <RESETFLAG (SEQF)>
                *00000010 LLLLLLHL 11111101 HHHHHHLH*;
                *00000001 LLLLLLLH 11111110 HHHHHHHL*;
                *00000010 LLLLLLHL 11111101 HHHHHHLH*;
                *00000100 LLLLLHLL 11111011 HHHHHLHH*; <RPT MatchPipeline >
                *00001000 LLLLHLLL 11110111 HHHHLHHH*; 
                *00010000 LLLHLLLL 11101111 HHHLHHHH*; <COND SEQF>
                *00100000 LLHLLLLL 11011111 HHLHHHHH*; 
                *01000000 LHLLLLLL 10111111 HLHHHHHH*; <CJMP MatchLabel>
                *10000000 HLLLLLLL 01111111 LHHHHHHH*; <FAIL_ON, TC_ON>
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*; <RPT SendPipeline>
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
}







