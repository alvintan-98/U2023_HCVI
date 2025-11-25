Unison:U1.0:S4.1;

Pattern PatternMultiSitePat {
Type Logic;
PinList = "TrigPins";
PinUsage "TrigPins" = GX;
AliasMap LTXC_MSDMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1 }

$Pat1
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*;  <RPT 11>
  *XX XX*; 
     
//1  
  *XX XX*; [ TRIG  ]
  *XX XX*; <RPT 11> 
  *XX XX*; <TC_OFF>
  *XX XX*; 
  *XX XX*; <LOOP_CPU> 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; <ENDLOOP_CPU>
  *XX XX*;
  *XX XX*; <TC_ON>
     
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*; 
  *XX XX*;  <RPT 11>
  *XX XX*;   
}
