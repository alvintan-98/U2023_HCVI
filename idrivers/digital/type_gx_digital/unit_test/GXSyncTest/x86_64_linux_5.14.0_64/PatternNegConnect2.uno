Unison:U1.0:S4.1;

Pattern PatternNegConnect2 {
Type Logic;
PinList = "P000+P001+P002";
PinUsage "P000+P001+P002" = GX;
AliasMap AliasMapSync;
Default WaveformTable W0;

SyncRef { SyncRowNegConnect1, SyncRowNegConnect2 }

$Pat1

/* PPP */
/* 001 */
/* 174 */
/* 050 */
/*'ABC'*/
  
  *000*;
  *000*; <RPT 10>
  *000*; [TRIG,]
  *000*; <RPT 9>
  *000*; [,TRIG]
  *000*; <RPT 26>
  *000*;
  *000*;
}
