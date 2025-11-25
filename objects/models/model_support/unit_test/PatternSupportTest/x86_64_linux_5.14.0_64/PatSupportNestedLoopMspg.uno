Unison:U0.2:S4.3;

Pattern PatSupportNestedLoopMspg {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = GX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;			" 0"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; 		" 1"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			" 2"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	" 3"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<LoopB 2>	" 4"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<LoopC 2>	" 5"
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <LoopD 2>	" 6"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;	<LoopE 2>	" 7"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;	<LoopF 2>	" 8"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;	<LoopG 2>	" 9"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<LoopH 2>	"10"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;	<JSR Mspg>	"11"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	<EndLoopH>	"12"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <EndLoopG>	"13"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *OSosOSosOSosOSosOSosOSosOSosOSos*;	<EndLoopF>	"14"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<EndLoopE>	"15"	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <EndLoopD>     	"16"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;	<EndLoopC>	"17"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;	<EndLoopB>	"18"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;	
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <EndLoopA>	"19"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			"20"
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;	<STOP_IDLE>	"21"
}







