Unison:U0.2:S4.3;

Pattern PatSupportInternalCJmp {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;	<ResetFlag (F2)>	" 0"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; 		" 1"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<Cond (F2)>	" 2"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <CJmp lbl1>	" 3"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 4"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 5"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		" 6"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			" 7"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			" 8"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			" 9"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"10"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"11"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"12"
$lbl1
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <SetFlag F1>	"13"
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			"14"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"15"	
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"16"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"17"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;	<Cond F1>	"18"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <Cjmp lbl2>	"19"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"20"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"21"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"22"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"23"
$lbl2
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"24"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; 		"25"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"26"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"27"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"28"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; 		"29"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"30"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<Cond F3>	"31"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CJmp lbl3>	"32"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"33"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"34"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;            	"35"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"36"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"37"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"38"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"39"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"40"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; 		"41"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"42"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"43"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"44"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;            	"45"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;              	"46"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;  		"47"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"48"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"49"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		"50"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;                	"51"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			"52"	
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			"53"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"54"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			"55"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			"56"		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			"57"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		"58"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"59"
$lbl3
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			"60"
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








