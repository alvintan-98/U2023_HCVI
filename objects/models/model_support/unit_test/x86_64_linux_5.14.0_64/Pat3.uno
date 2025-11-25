Unison:U0.2:S4.3;

MTDPattern Pat3 {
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

$Pat3
    *xxxxxxxxxxxxxxxx*; "frame 1"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *zZzZzZzZzZzZzZzZ*;  "frame 2"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 3"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 4"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 5"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 6"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 7"
    *ZzZzZzZzZzZzZzZz*; 
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 8"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 9"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;  "frame 10"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 11"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;  "frame 12"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 13"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;  "frame 14"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 15"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;  "frame 16"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 17"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 18"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 19"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 20"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$EndSA
    *ZZZZZZZZZZZZZZZZ*;  "frame 21"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 22"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 23"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 24"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*;  "frame 25"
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

$Pat3
    *xxxxxxxxxxxxxxxx*;  "frame 1"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 2"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 3"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 4"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 5"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 6"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 7"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;  "frame 8"
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 9"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 10"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 11"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 12"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 13"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 14"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 15"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;  "frame 16"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 17"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 18"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 19"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;  "frame 20"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$EndSA
    *ZZZZZZZZZZZZZZZZ*;  "frame 21"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 22"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 23"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 24"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*; "frame 25"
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

$Pat3
    *xxxxxxxxxxxxxxxx*; "frame 1"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;

    *ZzZzZzZzZzZzZzZz*; "frame 2"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;

    *ZzZzZzZzZzZzZzZz*; "frame 3"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;

    *ZzZzZzZzZzZzZzZz*; "frame 4"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;

    *ZzZzZzZzZzZzZzZz*; "frame 5"
    *zZzZzZzZzZzZzZzZ*;
    *ZzZzZzZzZzZzZzZz*;
    *zZzZzZzZzZzZzZzZ*;
    *ZoSNZoSNZoSNZoSN*;

    *zOZozOZozOZozOZo*;  "frame 6"
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;

    *sznZsznZsznZsznZ*; "frame 7"
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;

    *osNnosNnosNnosNn*; "frame 8"
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;

    *ZoSNZoSNZoSNZoSN*; "frame 9"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;

    *nZOSnZOSnZOSnZOS*; "frame 10"
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;

    *NnzONnzONnzONnzO*; "frame 11"
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;

    *SNszSNszSNszSNsz*; "frame 12"
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;

    *OSosOSosOSosOSos*; "frame 13"
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;

    *zOZozOZozOZozOZo*; "frame 14"
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;

    *sznZsznZsznZsznZ*; "frame 15"
    *SNszSNszSNszSNsz*;
    *ZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;

    *osNnosNnosNnosNn*; "frame 16"
    *OSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;

    *ZoSNZoSNZoSNZoSN*; "frame 17"
    *zOZozOZozOZozOZo*;
    *NnzONnzONnzONnzO*;
    *osNnosNnosNnosNn*;
    *OSosOSosOSosOSos*;

    *nZOSnZOSnZOSnZOS*; "frame 18"
    *sznZsznZsznZsznZ*;
    *SNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

    *ZZZZZZZZZZZZZZZZ*; "frame 19"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

    *ZZZZZZZZZZZZZZZZ*; "frame 20"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

$EndSA
    *ZZZZZZZZZZZZZZZZ*; "frame 21"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

    *ZZZZZZZZZZZZZZZZ*; "frame 22"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

    *ZZZZZZZZZZZZZZZZ*; "frame 23"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;

    *ZZZZZZZZZZZZZZZZ*; "frame 24"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
$LAST
    *xxxxxxxxxxxxxxxx*; "frame 25"
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxxxx*; 
}

