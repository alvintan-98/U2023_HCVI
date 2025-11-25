Unison:U1.0:S4.1;

Pattern PatternNegConnect2 {
Type Logic;
PinList = "P000+P001+P002";
PinUsage "P000+P001+P002" = PD;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SyncRowNegConnect1, SyncRowNegConnect2 }

$Pat1

/* PPP */
/* 000 */
/* 000 */
/* 012 */
  
  *LLL*;
  *LLL*; <RPT 10>
  *LLL*; [TRIG,]
  *LLL*; <RPT 9>
  *LLL*; [,TRIG]
  *LLL*; <RPT 26>
  *LLL*;
  *LLL*;
}
