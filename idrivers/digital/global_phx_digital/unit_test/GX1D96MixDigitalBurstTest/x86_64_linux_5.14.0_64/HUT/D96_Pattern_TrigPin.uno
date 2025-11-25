Unison:U0.2:S4.3;

Pattern PatternD96_TrigPin {
Type Logic;

PinList = "D96_TrigPins";
PinUsage "D96_TrigPins" = GX;
PinUsage "D96_TrigPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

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

                *L           0* ;
                *L           0* ; <RPT 19>
                *H           1* ;
                *L           0* ; <RPT 19>
                *L           0* ;
                *L           0* ; <RPT 19>
                *L           0* ;
                *L           0* ; <RPT 19>
                *L           0* ;  
                *L           0* ; <RPT 19>
                *L           0* ;    
}

