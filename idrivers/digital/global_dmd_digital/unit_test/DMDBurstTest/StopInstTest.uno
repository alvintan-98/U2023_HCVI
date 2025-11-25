Unison:U0.2:S4.3;

Pattern StopInstTest {

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;


$TestStop1_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <RESETFLAG (F1)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop1_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG (F1)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop2_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <RESETFLAG (F2)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; 
$TestStop2_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG (F2)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop3_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <RESETFLAG (F3)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop3_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <SETFLAG (F3)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop4_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; 
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop4_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; "The translator places SETFLAG(CPU) here for LOOP_CPU from next vector"
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <LOOP_CPU>
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; 
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <ENDLOOP_CPU>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>
$TestStop5_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; 
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop5_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RPT_CPU>
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop6_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <SETFLAG (F1)>
$TestStop6_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RESETFLAG (F1)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop7_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <SETFLAG (F2)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop7_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RESETFLAG (F2)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$TestStop8_START
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <SETFLAG (F3)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
$TestStop8_STOP	
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*; <RESETFLAG (F3)>
    *osNnosNnosNnosNnosNnosNnosNnosNn*; <RPT 128>
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <STOP_IDLE>

$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;
}


