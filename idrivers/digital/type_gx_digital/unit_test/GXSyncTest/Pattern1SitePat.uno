Unison:U1.0:S4.1;

Pattern Pattern1SitePat {
Type Logic;
PinList = "TrigPins";
PinUsage "TrigPins" = GX;
AliasMap LTXC_MSDMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1, SyncRowPat2, SyncRowPat3, SyncRowPat4, SyncRowPat5, SyncRowPat6, SyncRowPat7, SyncRowPat8 }

$Pat1
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*;  <RPT 11>
  *XXX XXX*; 
  
//1
  *XXX XXX*; [ TRIG,     ,     ,     ,     ,     ,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>

//2
  *XXX XXX*; [     , TRIG,     ,     ,     ,     ,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>

//3
  *XXX XXX*; [     ,     , TRIG,     ,     ,     ,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>
  
//4
  *XXX XXX*; [     ,     ,     , TRIG,     ,     ,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>

//5
  *XXX XXX*; [     ,     ,     ,     , TRIG,     ,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>

//6
  *XXX XXX*; [     ,     ,     ,     ,     , TRIG,     ,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>
  
//7
  *XXX XXX*; [     ,     ,     ,     ,     ,     , TRIG,     ]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>

//8
  *XXX XXX*; [     ,     ,     ,     ,     ,     ,     , TRIG]
  *XXX XXX*; <RPT 11> 
  *XXX XXX*; <TC_OFF>
  *XXX XXX*; 
  *XXX XXX*; <LOOP_CPU> 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; <ENDLOOP_CPU>
  *XXX XXX*;
  *XXX XXX*; <TC_ON>      

  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*; 
  *XXX XXX*;  <RPT 11>
  *XXX XXX*;   
}
