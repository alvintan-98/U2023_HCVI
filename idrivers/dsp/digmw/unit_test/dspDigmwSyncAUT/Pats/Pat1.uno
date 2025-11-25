Unison:U0.2:S4.3; /* 5.5 */

Pattern Pat1 {
Mode Digital;
Type Generic;
Default SignalHeader Hd1;
Default WaveformTable W0;

$Pat1
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*; "Pat1.evo LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 10>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo10*;
    *zOZozOZozOZozOZozOZozOZozOZozO00*;
    *NnzONnzONnzONnzONnzONnzONnzONn00*;
    *osNnosNnosNnosNnosNnosNnosNnos00*;
    *OSosOSosOSosOSosOSosOSosOSosOS00*;
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZ00*;
    *sznZsznZsznZsznZsznZsznZsznZsz00*;
    *SNszSNszSNszSNszSNszSNszSNszSN00*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo00*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ11*; <RPT 2048>
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 2000>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*;
}

