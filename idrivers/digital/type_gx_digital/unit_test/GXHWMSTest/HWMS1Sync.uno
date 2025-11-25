Unison:U1.0:S4.1;
Pattern HWMS1Sync {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable T0;
SyncRef { SyncIn1, SyncIn2 }

/* PPPPPP PPPPPP */
/* 000000 000000 */
/* 016723 016722 */
/* 004488 115599 */

  *111111 XXXXXX*; <SETFLAG(F1)> 
  *111111 XXXXXX*; <COND F1> 
  *111111 XXXXXX*; 
$flag_loop
  *111111 XXXXXX*; <CJMP flag_loop>
  *111111 XXXXXX*; 
  *111111 XXXXXX*; [TRIG, TRIG] 
  *111111 XXXXXX*; <SETFLAG(F2)> 
  *111111 XXXXXX*;
  *111111 XXXXXX*; <COND F2>
$flag_loop2
  *111111 XXXXXX*; <CJMP flag_loop2>
  *111111 XXXXXX*; 
  *111111 XXXXXX*; 
  *111111 XXXXXX*; 
  *111111 XXXXXX*; 
}
