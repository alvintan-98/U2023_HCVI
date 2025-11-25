Unison:U1.0c:S5.3;

Pattern Pat6 {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

$Pat6
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "Pat6.evo LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG(F1)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart1
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <COND F1>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CJMP LoopStart1>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG(F2)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart2
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <COND F2>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CJMP LoopStart2>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG(F3)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
$LoopStart3
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <COND F3>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CJMP LoopStart3>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}

