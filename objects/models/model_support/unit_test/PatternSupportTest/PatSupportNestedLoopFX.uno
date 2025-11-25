Unison:U0.2:S4.3;

Pattern PatSupportNestedLoopFX {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;			
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; 		
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 5>	
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;	<JSR Subroutine1>		
    *OSosOSosOSosOSosOSosOSosOSosOSos*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;			
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <EndLoopA>	
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>	
$LAST	
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <STOP_IDLE>     
$Subroutine1
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 4>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine2>
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine2
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 3>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine3> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine3
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine4> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine4
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine5> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine5
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine6> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine6
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine7> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine7
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine8> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine8
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <JSR Subroutine9> 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
$Subroutine9
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <LoopA 2>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;		
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <EndLoopA>	
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 		
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RET>		
}







