Unison:U1.0c:S5.3;
Pattern VPat1 {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 00000000 00000000 00000000 00000000
 00000000 00111111 11112222 22222233
 01234567 89012345 67890123 45678901
 -------- -------- -----------------
 AllBids
 -------- -------- -----------------
 
Mode Digital;  - No longer a setting
Type Generic;  - Changed to Logic/Scan/KeepAlive/APG
Default SignalHeader Hd1;  - Using PinList

";

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap WFCompilerAliasMap;
Default WaveformTable W0;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

$Pat1
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "Pat1.evo LTX"
$End2
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
$Begin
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
$End1
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
}

