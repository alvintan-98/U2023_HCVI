Unison:U0.2:S4.3;

Pattern PatternD96_TrigPat {
Type Logic;

PinList = "D96_TrigPins";
PinUsage "D96_TrigPins" = GX;
PinUsage "D96_TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SyncRef { SyncRowD96_Pat1 }

Comment = "
                 ----------- ----------  
                 D96_TrigOut D96_TrigIn  
                 ----------- ----------  
                 T           T    
                 r           r    
                 i           i    
                 g           g    
                 O           I    
                 u           n    
                 t                
                 0           0    
                 ----------- ----------  
                 Output      Input  
                 ----------- ----------  
";

                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*;  <RPT 11>
                *X           X*; 
                            
//1                         
                *X           X*; [ TRIG ]
                *X           X*; <RPT 11> 
                *X           X*; <TC_OFF>
                *X           X*; 
                *X           X*; <LOOP_CPU> 
                *X           X*; 
                *X           X*; 
                *X           X*; <ENDLOOP_CPU>
                *X           X*;
                *X           X*; <TC_ON>
                         
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*; 
                *X           X*;  <RPT 11>
                *X           X*;   
}

