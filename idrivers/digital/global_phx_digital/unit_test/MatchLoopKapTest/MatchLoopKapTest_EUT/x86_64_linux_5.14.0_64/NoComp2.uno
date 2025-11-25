Unison:U0.2:S4.3;

Pattern DP_Pattern1 {
Type Logic;

PinList = "PG_DPIN";
PinUsage  "PG_DPIN" = D96;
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

                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
                *00000000 LLLLLLLL 00000000 LLLLLLLL*;
}




