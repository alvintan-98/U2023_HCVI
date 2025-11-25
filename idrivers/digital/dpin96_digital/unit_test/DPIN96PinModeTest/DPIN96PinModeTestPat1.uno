Unison:U1.0c:S5.3;

Pattern DPIN96PinModeTestPat1 {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP
 00000000000000000000000000000000
 00000000001111111111222222222233
 01234567890123456789012345678901
 --------------------------------

";

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W1;
Default Vector *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;

$DPIN96PinModeTestPat1
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*;
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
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
}

