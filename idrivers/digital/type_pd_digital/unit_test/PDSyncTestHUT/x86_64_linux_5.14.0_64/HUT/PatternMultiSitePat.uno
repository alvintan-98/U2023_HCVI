Unison:U1.0:S4.1;

Pattern PatternMultiSitePat {
Type Logic;
PinList = "TrigOut";
PinUsage "TrigOut" = PD;
AliasMap AliasMapSync_pat;
Default WaveformTable W0;

SyncRef { SyncRowPat1 }

$Pat1
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*;  <RPT 11>
  *XX*; 
   
//1
  *XX*; [ TRIG  ]
  *XX*; <RPT 11> 
  *XX*; <TC_OFF>
  *XX*; 
  *XX*; <LOOP_CPU> 
  *XX*; 
  *XX*; 
  *XX*; <ENDLOOP_CPU>
  *XX*;
  *XX*; <TC_ON>
   
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*; 
  *XX*;  <RPT 11>
  *XX*;   
}
