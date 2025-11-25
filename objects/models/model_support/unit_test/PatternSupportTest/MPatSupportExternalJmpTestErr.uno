Unison:U0.2:S4.3;

Pattern PatSupportExternalJmpTest {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;			" 0"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; 		" 1"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		" 2"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			" 3"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			" 4"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <jmp extlblErr>	" 5"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 6"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			" 7"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			" 8"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 9"
$extlbl2
    *OSosOSosOSosOSosOSosOSosOSosOSos*;  		"10"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"11"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"12"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"13"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"14"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; 		"15"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"16"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"17"
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			"18"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; 		"19"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"20"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"21"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"22"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"23"
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>	"24"
$LAST	
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 		"25"
}








