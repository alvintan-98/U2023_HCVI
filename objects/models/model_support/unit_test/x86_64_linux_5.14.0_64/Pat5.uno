Unison:U0.2:S4.3;

MTDPattern Pat5 {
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
    *ZoSNZoSNZoSNZoSN*; "frame 11"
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
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 14"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 15"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 16"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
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
    *ZoSNZoSNZoSNZoSN*; "frame 11"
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
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*; "frame 14"
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
    *ZZZZZZZZZZZZZZZZ*;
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
SubsetPins hd1 = "HbusAlt";
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;
Default Vector *xxxxxxxxxxxxxxxx*;

    *xxxxxxxxxxxxxxxx* W0, hd1; "frame 1"
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZoSNZoSNZoSNZoSN* W0, hd1;
    *zOZozOZozOZozOZo* W0, hd1; "frame 2"
    *NnzONnzONnzONnzO* W0, hd1;
    *osNnosNnosNnosNn* W0, hd1;
    *OSosOSosOSosOSos* W0, hd1;
    *nZOSnZOSnZOSnZOS* W0, hd1;
    *sznZsznZsznZsznZ* W0, hd1; "frame 3"
    *SNszSNszSNszSNsz* W0, hd1;
    *ZoSNZoSNZoSNZoSN* W0, hd1;
    *zOZozOZozOZozOZo* W0, hd1;
    *NnzONnzONnzONnzO* W0, hd1;
    *osNnosNnosNnosNn* W0, hd1; "frame 4"
    *OSosOSosOSosOSos* W0, hd1;
    *nZOSnZOSnZOSnZOS* W0, hd1;
    *sznZsznZsznZsznZ* W0, hd1;
    *SNszSNszSNszSNsz* W0, hd1;
    *nZOSnZOSnZOSnZOS* W0, hd1; <LOOPA 5> "frame 5 - 9"
    *sznZsznZsznZsznZ* W0, hd1;
    *SNszSNszSNszSNsz* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1; <ENDLOOPA>
    *ZZZZZZZZZZZZZZZZ* W0, hd1; "frame 10"
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1; "frame 11"
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *ZZZZZZZZZZZZZZZZ* W0, hd1;
    *xxxxxxxxxxxxxxxx* W0, hd1; "frame 12"
    *xxxxxxxxxxxxxxxx* W0, hd1; 
}

