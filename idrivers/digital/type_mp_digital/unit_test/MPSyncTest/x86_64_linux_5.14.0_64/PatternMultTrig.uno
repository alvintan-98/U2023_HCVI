Unison:U0.2:S4.3;

Pattern PatternMultTrig {
Type Logic;
PinList = "PinGroupSyncSrc";
DataRatio 8 = "PinGroupSyncSrc";
PinUsage "PinGroupSyncSrc" = MP;
Bus BusA { Pins = "PinGroupSyncSrc"; }
AliasMap LTXC_MPMap;
Default WaveformTable W0;

SyncRef { SyncRow0, SyncRow1, SyncRow2, SyncRow3, SyncRow4, SyncRow5, SyncRow6, SyncRow7 }

$Pat1
*00000000* ; <RPT 450>
*00000000* ; [TRIG,    ,    ,    ,    ,    ,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,TRIG,    ,    ,    ,    ,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,TRIG,    ,    ,    ,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,    ,TRIG,    ,    ,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,    ,    ,TRIG,    ,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,    ,    ,    ,TRIG,    ,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,    ,    ,    ,    ,TRIG,    ]
*00000000* ; <RPT 290>
*00000000* ; [    ,    ,    ,    ,    ,    ,    ,TRIG]
$EndSA
*00000000* ; 
$LAST
*00000000* ; 
}
