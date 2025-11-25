Unison:U0.2:S4.3;

MTDPattern Pat4 {
    DomainGroup DG1 {
	PeriodRatio = 4;
        Domain D40M {
	    DomainRatio = 10;
        }
        Domain D80M {
	    DomainRatio = 5;
        }
        Domain D50M {
            DomainRatio = 8;
        }
    }
}

Domain D40M {
Type Logic;
PinList = "Lbus";
PinUsage "Lbus" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;
Default Vector *xxxxxxxxxxxxxxxx*;

$Pat4
    *xxxxxxxxxxxxxxxx*; "frame 1"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 2"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 3"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 4"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZoSNZoSNZoSNZoSN*; "frame 5"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; "frame 6"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 7"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; "frame 8"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 9"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; "frame 10"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; <Loop_CPU> "frame 11"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; "frame 12"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*; "frame 13"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; <EndLoop_CPU>
    *ZZZZZZZZZZZZZZZZ*; "frame 14"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$EndSA
    *ZZZZZZZZZZZZZZZZ*; "frame 15"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 16"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*; "frame 17"
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
}

Domain D80M {
Type Logic;
PinList = "Mbus";
PinUsage "Mbus" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;
Default Vector *xxxxxxxxxxxxxxxx*;

$Pat4
    *xxxxxxxxxxxxxxxx*; "frame 1"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 2"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 3"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 4"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZoSNZoSNZoSNZoSN*; "frame 5"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 6"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 7"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 8"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 9"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 10"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; <Loop_CPU>  "frame 11"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 12"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*; "frame 13"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; <EndLoop_CPU>
    *ZZZZZZZZZZZZZZZZ*; "frame 14"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$EndSA
    *ZZZZZZZZZZZZZZZZ*; "frame 15"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 16"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*; "frame 17"
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
}

Domain D50M {
Type Logic;
PinList = "Hbus";
PinUsage "Hbus" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;
Default Vector *xxxxxxxxxxxxxxxx*;

$Pat4
    *xxxxxxxxxxxxxxxx*; "frame 1"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*; "frame 2"
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*; "frame 3"
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*; "frame 4"
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 5"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*; "frame 6"
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*; "frame 7"
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*; "frame 8"
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; "frame 9"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*; "frame 10"
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*; <Loop_CPU> "frame 11"
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*; "frame 12"
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*; "frame 13"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*; <EndLoop_CPU>
    *nZOSnZOSnZOSnZOS*; "frame 14"
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$EndSA
    *ZZZZZZZZZZZZZZZZ*; "frame 15"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 16"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*; "frame 17"
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
}

