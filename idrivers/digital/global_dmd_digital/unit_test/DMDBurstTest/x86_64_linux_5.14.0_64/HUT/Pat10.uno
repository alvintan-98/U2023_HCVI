Unison:U1.0c:S5.3;

Pattern Pat10 {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

$Pat10
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "Pat10.evo LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart1
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <CLOOPA 10>   // only 1 execution of loop
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*; 
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CENDLOOPA F1>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; 
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG(F2)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart2
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <CLOOPB 100000>  // wait for flag clear
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*; 
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CENDLOOPB F2>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;  <SETFLAG(F3)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart3
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <CLOOPA 100000>  // wait for flag clear
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*; 
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CENDLOOPA F3>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}

