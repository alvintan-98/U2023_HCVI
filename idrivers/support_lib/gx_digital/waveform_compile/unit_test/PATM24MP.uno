Unison:U0.2:S4.3;

Pattern PATM24 {
Type USeq;
PinList = "M24Pins";
PinUsage "M24Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable T0;
Default Vector *XXXXXXXXXXXXXXXXXXXXXXXX*;
USeqPins port1 = "PG1a";
USeqPins port2 = "PG2a";


$PATM24
  *00000000* T0, port1; <USEQ 250>
  *11111111* T0, port1; 
  *XXXXXXXX* T0, port1; <CLOOPA 100>
  *10101010* T0, port1;
  *11110000* T0, port1;
  *00001111* T0, port1; <RPT MatchPipeline>
  *01010101* T0, port1;
  *10101010* T0, port1; <CENDLOOPA SEQF>
  *11110000* T0, port1;
  *00001111* T0, port1;
  *01010101* T0, port1;
  *10101010* T0, port1;
  *11110000* T0, port1;
  *00001111* T0, port1;
  *01010101* T0, port1;
  *10101010* T0, port1;
  *11110000* T0, port1;
  *00001111* T0, port1;
  *01010101* T0, port1;
  *10101010* T0, port1;
  *11110000* T0, port1;
  *00001111* T0, port1;
  *01010101* T0, port1;
  *XXXXXXXX* T0, port1;
  *11111111* T0, port1;
  *11111111* T0, port1;
  *LLLLLLLL* T0, port1;
  *HHHHHHHH* T0, port1;
  *XXXXXXXX* T0, port1;
  *HLHLHLHL* T0, port1;
  *HHHHLLLL* T0, port1;
  *LLLLHHHH* T0, port1;
  *LHLHLHLH* T0, port1;
  *HLHLHLHL* T0, port1;
  *HHHHLLLL* T0, port1;
  *LLLLHHHH* T0, port1;
  *LHLHLHLH* T0, port1;
  *HLHLHLHL* T0, port1;
  *HHHHLLLL* T0, port1;
  *LLLLHHHH* T0, port1;
  *LHLHLHLH* T0, port1;
  *HLHLHLHL* T0, port1;
  *HHHHLLLL* T0, port1;
  *LLLLHHHH* T0, port1;
  *LHLHLHLH* T0, port1;
  *XXXXXXXX* T0, port1;
  *HHHHHHHH* T0, port1; //<RET>
  *LLLLLLLL* T0, port1; <USEQ_END>

  *00000000* T0, port2; <USEQ 252>
  *11111111* T0, port2; 
  *XXXXXXXX* T0, port2; <CLOOPA 100>
  *10101010* T0, port2;
  *11110000* T0, port2;
  *00001111* T0, port2; <RPT MatchPipeline>
  *01010101* T0, port2;
  *10101010* T0, port2; <CENDLOOPA SEQF>
  *11110000* T0, port2;
  *00001111* T0, port2;
  *01010101* T0, port2;
  *10101010* T0, port2;
  *11110000* T0, port2;
  *00001111* T0, port2;
  *01010101* T0, port2;
  *10101010* T0, port2;
  *11110000* T0, port2;
  *00001111* T0, port2;
  *01010101* T0, port2;
  *10101010* T0, port2;
  *11110000* T0, port2;
  *00001111* T0, port2;
  *01010101* T0, port2;
  *XXXXXXXX* T0, port2;
  *11111111* T0, port2;
  *11111111* T0, port2;
  *LLLLLLLL* T0, port2;
  *HHHHHHHH* T0, port2;
  *XXXXXXXX* T0, port2;
  *HLHLHLHL* T0, port2;
  *HHHHLLLL* T0, port2;
  *LLLLHHHH* T0, port2;
  *LHLHLHLH* T0, port2;
  *HLHLHLHL* T0, port2;
  *HHHHLLLL* T0, port2;
  *LLLLHHHH* T0, port2;
  *LHLHLHLH* T0, port2;
  *HLHLHLHL* T0, port2;
  *HHHHLLLL* T0, port2;
  *LLLLHHHH* T0, port2;
  *LHLHLHLH* T0, port2;
  *HLHLHLHL* T0, port2;
  *HHHHLLLL* T0, port2;
  *LLLLHHHH* T0, port2;
  *LHLHLHLH* T0, port2;
  *XXXXXXXX* T0, port2;
  *HHHHHHHH* T0, port2; //<RET>
  *LLLLLLLL* T0, port2; <USEQ_END>
}
