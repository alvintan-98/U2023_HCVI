Unison:U0.2:S4.3;

Pattern PatSupportNestedLoopMspgSub {
Type USeq;
PinList = "AllPins";
USeqPins USeqPort1 = "AllPins";
PinUsage "AllPins" = GX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$Mspg
    *sznZsznZsznZsznZsznZsznZsznZsznZ* USeqPort1;	<USEQ 100>	"62"
    *zOZozOZozOZozOZozOZozOZozOZozOZo* USeqPort1; <LoopA 2>	" 3"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN* USeqPort1;	<LoopB 2>	" 4"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN* USeqPort1;	<LoopC 2>	" 5"
    *OSosOSosOSosOSosOSosOSosOSosOSos* USeqPort1; <LoopD 2>	" 6"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* USeqPort1;	
    *OSosOSosOSosOSosOSosOSosOSosOSos* USeqPort1; <EndLoopD>     	"16"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* USeqPort1;	
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS* USeqPort1;	<EndLoopC>	"17"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* USeqPort1;	
    *sznZsznZsznZsznZsznZsznZsznZsznZ* USeqPort1;	<EndLoopB>	"18"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* USeqPort1;	
    *SNszSNszSNszSNszSNszSNszSNszSNsz* USeqPort1; <EndLoopA>	"19"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* USeqPort1;	
    *SNszSNszSNszSNszSNszSNszSNszSNsz* USeqPort1;	<USEQ_END>	"63"
}







