Unison:U0.2:S4.3;

Pattern PatSupportSLSimple {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "Pat1.evo LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <RPT 100000> 
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <RPT 2000>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; < RPT MatchPipeline >
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
}



