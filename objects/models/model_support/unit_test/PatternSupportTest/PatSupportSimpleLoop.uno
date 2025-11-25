Unison:U0.2:S4.3;

Pattern PatSupportSimpleLoop {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;			" 0"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; 		" 1"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 2"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 10>	" 3"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 4"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 5"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		" 6"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			" 7"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			" 8"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			" 9"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"10"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"11"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"12"
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <EndLoopA>	"13"
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			"14"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"15"	
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"16"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"17"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"18"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <LoopA 6>	"19"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"20"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"21"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"22"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"23"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <EndLoopA>	"24"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"25"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"26"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"27"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"28"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; 		"29"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"30"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"31"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <LoopB 5>	"32"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"33"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"34"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <EndLoopB>	"35"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"36"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"37"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"38"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"39"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"40"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; 		"41"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"42"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"43"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"44"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 8>	"45"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"46"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	"47"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"48"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"49"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"50"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <LoopB 7>   	"51"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"52"	
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"53"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"54"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"55"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"56"		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"57"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"58"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"59"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <EndLoopB>	"60"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; 		"61"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"62"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"63"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"64"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"65"
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>	"66"
$LAST	
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 		"67"
}







