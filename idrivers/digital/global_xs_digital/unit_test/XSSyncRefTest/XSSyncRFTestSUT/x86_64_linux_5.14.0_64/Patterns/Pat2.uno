Unison:U1.0:S4.1;

Pattern Pat2 {
Type Logic;
PinList = "FX";
PinUsage "FX" = FX;
AliasMap LTXC_MSDMap;
Default WaveformTable W0;

SyncRef { PAT1 , PAT2 }

$Pat2
  *00*; 
  *00*; 
  *00*; 
  *00*; 
  *10*; 
  *00*; 
  *00*; 
  *00*; [ TRIG,     ]
  *00*;
  *00*; 
  *00*; 
  *01*; 
  *00*; 
  *00*; [     , TRIG]
  *00*; 
  *00*; 
  *00*; 
  *00*; 
  *00*; 
  *00*;  
  *00*;   
}
