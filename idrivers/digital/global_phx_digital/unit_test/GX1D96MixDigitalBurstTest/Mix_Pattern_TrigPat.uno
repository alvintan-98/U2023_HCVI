Unison:U0.2:S4.3;

Pattern PatternMix_TrigPat {
Type Logic;

PinList = "TrigPins";
PinUsage "TrigPins" = GX;
PinUsage "TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SyncRef { SyncRowMix_Pat1, SyncRowMix_Pat2, SyncRowMix_Pat3, SyncRowMix_Pat4 }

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

                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*;  <RPT 11>
                *XXXX    XXXX*; 
                        
//1                     
                *XXXX    XXXX*; [ TRIG,     ,     ,     ]
                *XXXX    XXXX*; <RPT 11> 
                *XXXX    XXXX*; <TC_OFF>
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <LOOP_CPU> 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <ENDLOOP_CPU>
                *XXXX    XXXX*;
                *XXXX    XXXX*; <TC_ON>
                        
//2                     
                *XXXX    XXXX*; [     , TRIG,     ,     ]
                *XXXX    XXXX*; <RPT 11> 
                *XXXX    XXXX*; <TC_OFF>
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <LOOP_CPU> 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <ENDLOOP_CPU>
                *XXXX    XXXX*;
                *XXXX    XXXX*; <TC_ON>
                        
//3                     
                *XXXX    XXXX*; [     ,     , TRIG,     ]
                *XXXX    XXXX*; <RPT 11> 
                *XXXX    XXXX*; <TC_OFF>
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <LOOP_CPU> 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <ENDLOOP_CPU>
                *XXXX    XXXX*;
                *XXXX    XXXX*; <TC_ON>
                        
//4                     
                *XXXX    XXXX*; [     ,     ,     , TRIG]
                *XXXX    XXXX*; <RPT 11> 
                *XXXX    XXXX*; <TC_OFF>
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <LOOP_CPU> 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; <ENDLOOP_CPU>
                *XXXX    XXXX*;
                *XXXX    XXXX*; <TC_ON>
                        
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*; 
                *XXXX    XXXX*;  <RPT 11>
                *XXXX    XXXX*;   
}

