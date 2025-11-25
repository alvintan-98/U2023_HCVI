Unison:U0.2:S4.3;

Pattern GX_SingleSeg_Pattern1 {
Type Logic;

PinList = "DP_PinsC_0_3+DP_PinsD_0_3";
PinUsage  "DP_PinsC_0_3+DP_PinsD_0_3" = GX;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;
Default Vector  *0000     LLLL    *;

Comment = "
                 -----------------
                 DP_PinsC DP_PinsD
                 _0_3     _0_3
                 -----------------
                 PPPP     PPPP    
                 CCCC     DDDD    
                 0000     0000    
                 0123     0123    
                 -----------------
                 Input    Output  
                 -----------------
                 X1       X1      
                 -----------------
";

                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *0000     LLLL    *;
                *0000     LLLL    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0101     LHLH    *;
                *1010     HLHL    *;
                *1010     HLHL    *;
                *0101     LHLH    *;
                *0111     LHHH    *; <LOOPA 100>
                *1011     HLHH    *;
                *1101     HHLH    *;
                *1110     HHHL    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1111     HHHH    *;
                *1110     HHHL    *;
                *1101     HHLH    *;
                *1011     HLHH    *; <ENDLOOPA>
                *0111     LHHH    *;
                *0000     LLLL    *;
                *1111     HHHH    *;
                *0000     LLLL    *;
}
