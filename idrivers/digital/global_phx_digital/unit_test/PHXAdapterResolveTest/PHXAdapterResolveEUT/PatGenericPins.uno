Unison:U0.2:S4.3;

Pattern PatGenericPins {
Type Logic;

PinList = "PG_GenericPins";
PinUsage  "PG_GenericPins" = D96;
PinUsage  "PG_GenericPins" = GX;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;
Default Vector  *XXXXXXXX XXXXXXXX*;

Comment = "
                 -------- -------- 
                 DP_PinsA DP_PinsB 
                 -------- -------- 
                 PPPPPPPP PPPPPPPP 
                 AAAAAAAA BBBBBBBB 
                 00000000 00000000 
                 01234567 01234567 
                 -------- -------- 
                 Input    Output   
                 -------- -------- 
                 X1       X1       
                 -------- -------- 
";

                *00000000 LLLLLLLL *;
                *00000000 LLLLLLLL *;
                *11111111 HHHHHHHH *; <FAIL_SEQF, TC_OFF>
                *00000000 LLLLLLLL *; <CLOOPA 1000>
                *00000000 LLLLLLLL *; <RESETFLAG (SEQF)>
                *11111111 HHHHHHHH *;
                *00000000 LLLLLLLL *; <SetFlag (F1)>
                *01010101 LHLHLHLH *; <CLOOPB 500>
                *10101010 HLHLHLHL *;
                *00000000 LLLLLLLL *;
                *10101010 HLHLHLHL *; <CENDLOOPB F1>
                *01010101 LHLHLHLH *; <RPT MatchPipeline>
                *00000000 LLLLLLLL *;
                *10000000 HLLLLLLL *; <CENDLOOPA SEQF>
                *01000000 LHLLLLLL *; <FAIL_ON, TC_ON>
                *00100000 LLHLLLLL *;
                *00010000 LLLHLLLL *; <FAIL_SEQF, TC_OFF>
   $MatchLabel  *00001000 LLLLHLLL *;
                *00000100 LLLLLHLL *; <RESETFLAG (SEQF)>
                *00000010 LLLLLLHL *;
                *00000001 LLLLLLLH *;
                *00000010 LLLLLLHL *;
                *00000100 LLLLLHLL *;
                *00001000 LLLLHLLL *; <RPT MatchPipeline >
                *00010000 LLLHLLLL *;
                *00100000 LLHLLLLL *; <COND SEQF>
                *01000000 LHLLLLLL *; <CJMP MatchLabel>
                *10000000 HLLLLLLL *; <FAIL_ON, TC_ON>
                *00000000 LLLLLLLL *;
                *00000000 LLLLLLLL *;
                *00000000 LLLLLLLL *;
                *00000000 LLLLLLLL *;
}







