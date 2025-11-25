Unison:U0.2:S4.3;

Pattern PatSupportSLSimple {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;




$start
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; "Pat1.evo LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 31>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;
    *zOZozOZozOZozOZozOZozOZozOZozOZo*; <RPT 100000> 
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <RPT 2000>
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; < TC_OFF, FAIL_SEQF>  // turn off fail and count 
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*; < CLOOPA 65000 >
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*; <RESETFLAG (SEQF)>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*; <RPT 33>             // wait for the pipeline delay     
    *zOZozOZozOZozOZozOZozOZozOZozOZo*;
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;
    *osNnosNnosNnosNnosNnosNnosNnosNn*;
    *OSosOSosOSosOSosOSosOSosOSosOSos*; <CENDLOOPA SEQF>     // end of conditional loop break if match   
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*; <TC_ON, FAIL_ON>   
    *sznZsznZsznZsznZsznZsznZsznZsznZ*; <COND SEQF>          // if no match
    *sznZsznZsznZsznZsznZsznZsznZsznZ*; <CJMP timeoutZ>      // jump to timeout 
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*; <JMP EndSA>
$timeoutZ
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
}



