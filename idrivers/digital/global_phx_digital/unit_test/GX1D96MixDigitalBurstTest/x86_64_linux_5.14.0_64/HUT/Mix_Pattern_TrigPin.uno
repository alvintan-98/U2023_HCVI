Unison:U0.2:S4.3;

Pattern PatternMix_TrigPin {
Type Logic;

PinList = "TrigPins";
PinUsage "TrigPins" = GX;
PinUsage "TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

Comment = "
                 ------- ------  
                 TrigOut TrigIn  
                 ------- ------  
                 TTTT    TTTT    
                 rrrr    rrrr    
                 iiii    iiii    
                 gggg    gggg    
                 OOOO    IIII    
                 uuuu    nnnn    
                 tttt            
                 0123    0123    
                 ------  ------  
                 Output  Input  
                 ------  ------  
";

                *LLLL    0000* ;
                *LLLL    0000* ; <RPT 19>
                *HLLL    1000* ;
                *LLLL    0000* ; <RPT 19>
                *LHLL    0100* ;
                *LLLL    0000* ; <RPT 19>
                *LLHL    0010* ;
                *LLLL    0000* ; <RPT 19>
                *LLLH    0001* ;  
                *LLLL    0000* ; <RPT 19>     
                *LLLL    0000* ;
}

