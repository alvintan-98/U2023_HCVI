Unison:U1.0:S4.1;

Pattern Pattern1SitePat {
Type Logic;
PinList = "TrigOut";
PinUsage "TrigOut" = PD;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1, SyncRowPat2, SyncRowPat3, SyncRowPat4, SyncRowPat5, SyncRowPat6, SyncRowPat7, SyncRowPat8 }

$Pat1
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*;  <RPT 11>
  *XXXX*; 
  
//1
  *XXXX*; [ TRIG,     ,     ,     ,     ,     ,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>

//2
  *XXXX*; [     , TRIG,     ,     ,     ,     ,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>

//3
  *XXXX*; [     ,     , TRIG,     ,     ,     ,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>
  
//4
  *XXXX*; [     ,     ,     , TRIG,     ,     ,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>

//5
  *XXXX*; [     ,     ,     ,     , TRIG,     ,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>

//6
  *XXXX*; [     ,     ,     ,     ,     , TRIG,     ,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>
  
//7
  *XXXX*; [     ,     ,     ,     ,     ,     , TRIG,     ]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>

//8
  *XXXX*; [     ,     ,     ,     ,     ,     ,     , TRIG]
  *XXXX*; <RPT 11> 
  *XXXX*; <TC_OFF>
  *XXXX*; 
  *XXXX*; <LOOP_CPU> 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; <ENDLOOP_CPU>
  *XXXX*;
  *XXXX*; <TC_ON>      

  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*; 
  *XXXX*;  <RPT 11>
  *XXXX*;   
}







