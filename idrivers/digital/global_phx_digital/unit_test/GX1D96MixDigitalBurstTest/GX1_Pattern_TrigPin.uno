Unison:U0.2:S4.3;

Pattern PatternGX1_TrigPin {
Type Logic;

PinList = "GX1_TrigPins";
PinUsage "GX1_TrigPins" = GX;
PinUsage "GX1_TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

Comment = "
                 ----------- ----------  
                 GX1_TrigOut GX1_TrigIn  
                 ----------- ----------  
                 TTT         TTT    
                 rrr         rrr    
                 iii         iii    
                 ggg         ggg    
                 OOO         III    
                 uuu         nnn    
                 ttt                
                 012         012    
                 ----------- ----------  
                 Output      Input  
                 ----------- ----------  
";

                *LLL         000* ;
                *LLL         000* ; <RPT 19>
                *HLL         100* ;
                *LLL         000* ; <RPT 19>
                *LHL         010* ;
                *LLL         000* ; <RPT 19>
                *LLH         001* ;
                *LLL         000* ; <RPT 19>
                *LLL         000* ;  
                *LLL         000* ; <RPT 19>     
}

