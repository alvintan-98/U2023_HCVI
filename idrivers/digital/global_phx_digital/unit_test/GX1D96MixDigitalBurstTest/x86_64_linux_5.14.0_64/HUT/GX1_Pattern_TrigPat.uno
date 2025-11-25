Unison:U0.2:S4.3;

Pattern PatternGX1_TrigPat {
Type Logic;

PinList = "GX1_TrigPins";
PinUsage "GX1_TrigPins" = GX;
PinUsage "GX1_TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SyncRef { SyncRowGX1_Pat1, SyncRowGX1_Pat2, SyncRowGX1_Pat3 }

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

                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*;  <RPT 11>
                *XXX         XXX*; 
                            
//1                         
                *XXX         XXX*; [ TRIG,     ,     ]
                *XXX         XXX*; <RPT 11> 
                *XXX         XXX*; <TC_OFF>
                *XXX         XXX*; 
                *XXX         XXX*; <LOOP_CPU> 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; <ENDLOOP_CPU>
                *XXX         XXX*;
                *XXX         XXX*; <TC_ON>
                            
//2                         
                *XXX         XXX*; [     , TRIG,     ]
                *XXX         XXX*; <RPT 11> 
                *XXX         XXX*; <TC_OFF>
                *XXX         XXX*; 
                *XXX         XXX*; <LOOP_CPU> 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; <ENDLOOP_CPU>
                *XXX         XXX*;
                *XXX         XXX*; <TC_ON>
                            
//3                         
                *XXX         XXX*; [     ,     , TRIG]
                *XXX         XXX*; <RPT 11> 
                *XXX         XXX*; <TC_OFF>
                *XXX         XXX*; 
                *XXX         XXX*; <LOOP_CPU> 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; <ENDLOOP_CPU>
                *XXX         XXX*;
                *XXX         XXX*; <TC_ON>
                         
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*; 
                *XXX         XXX*;  <RPT 11>
                *XXX         XXX*;   
}

