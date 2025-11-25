Unison:U0.2:S4.3;

Pattern PatSupportSLMultiplePeriods {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$PStart
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W1;                " 0"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*;    <RPT 31>	  " 1"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			  " 2"
    *zOZozOZozOZozOZozOZozOZozOZozOZo* W2; <RPT 100000>   " 3"
    *NnzONnzONnzONnzONnzONnzONnzONnzO* W3;		  " 4"
    *osNnosNnosNnosNnosNnosNnosNnosNn*;			  " 5"
    *OSosOSosOSosOSosOSosOSosOSosOSos*;    <RPT 2000>	  " 6"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS* W1;		  " 7"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			  " 8"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			  " 9"
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZoSN*;			  "10"
    *zOZozOZozOZozOZozOZozOZozOZozOZo* W4;		  "11"
    *NnzONnzONnzONnzONnzONnzONnzONnzO*;			  "12"
    *osNnosNnosNnosNnosNnosNnosNnosNn*;			  "13"
    *OSosOSosOSosOSosOSosOSosOSosOSos*;			  "14"
    *nZOSnZOSnZOSnZOSnZOSnZOSnZOSnZOS*;			  "15"
    *sznZsznZsznZsznZsznZsznZsznZsznZ*;			  "16"
    *SNszSNszSNszSNszSNszSNszSNszSNsz*;			  "17"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ* W3; <RPT 26>	  "18"
$EndSA							      
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ*;    <RPT 10>	  "19"
$LAST							      
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W2; <RPT 5>	  "20"
}



