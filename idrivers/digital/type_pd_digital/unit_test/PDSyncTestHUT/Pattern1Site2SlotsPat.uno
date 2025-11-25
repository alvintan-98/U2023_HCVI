Unison:U1.0:S4.1;

Pattern Pattern1SitePat {
Type Logic;
PinList = "TrigOut";
PinUsage "TrigOut" = PD;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1, SyncRowPat2, SyncRowPat3, SyncRowPat4, SyncRowPat5, SyncRowPat6, SyncRowPat7, SyncRowPat8 }

$Pat1
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*;  <RPT 11>
  *XXXXXXXX*; 
  
//1
  *XXXXXXXX*; [ TRIG,     ,     ,     ,     ,     ,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>

//2
  *XXXXXXXX*; [     , TRIG,     ,     ,     ,     ,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>

//3
  *XXXXXXXX*; [     ,     , TRIG,     ,     ,     ,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>
  
//4
  *XXXXXXXX*; [     ,     ,     , TRIG,     ,     ,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>

//5
  *XXXXXXXX*; [     ,     ,     ,     , TRIG,     ,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>

//6
  *XXXXXXXX*; [     ,     ,     ,     ,     , TRIG,     ,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>
  
//7
  *XXXXXXXX*; [     ,     ,     ,     ,     ,     , TRIG,     ]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>

//8
  *XXXXXXXX*; [     ,     ,     ,     ,     ,     ,     , TRIG]
  *XXXXXXXX*; <RPT 11> 
  *XXXXXXXX*; <TC_OFF>
  *XXXXXXXX*; 
  *XXXXXXXX*; <LOOP_CPU> 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; <ENDLOOP_CPU>
  *XXXXXXXX*;
  *XXXXXXXX*; <TC_ON>      

  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*; 
  *XXXXXXXX*;  <RPT 11>
  *XXXXXXXX*;   
}







