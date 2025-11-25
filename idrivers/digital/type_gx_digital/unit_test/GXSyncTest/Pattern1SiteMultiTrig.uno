Unison:U1.0:S4.1;

Pattern PatternMultTrig {
Type Logic;
PinList = "TrigOut";
PinUsage "TrigOut" = GX;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRow0, SyncRow1, SyncRow2, SyncRow3, SyncRow4, SyncRow5, SyncRow6, SyncRow7 }

$Pat1
/* PPP */
/* 001 */
/* 174 */
/* 050 */
/*'ABC'*/

  *000* ; <RPT 450>
  *000* ; [TRIG,    ,    ,    ,    ,    ,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,TRIG,    ,    ,    ,    ,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,TRIG,    ,    ,    ,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,    ,TRIG,    ,    ,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,    ,    ,TRIG,    ,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,    ,    ,    ,TRIG,    ,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,    ,    ,    ,    ,TRIG,    ]
  *000* ; <RPT 290>
  *000* ; [    ,    ,    ,    ,    ,    ,    ,TRIG]
$EndSA
  *000* ; 
$LAST
  *000* ; 
}
