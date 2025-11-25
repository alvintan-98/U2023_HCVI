Unison:U0.2:S4.3;

Pattern PATM8 {
Type USeq;
PinList = "M8Pins";
PinUsage "M8Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable T0;
Default Vector *XXXXXXXX*;
USeqPins mspgPins = "M8Pins";


$PATM8
  *00000000* T0, mspgPins; <USEQ 250>
  *11111111* T0, mspgPins; 
  *XXXXXXXX* T0, mspgPins; <CLOOPA 100>
  *10101010* T0, mspgPins;
  *11110000* T0, mspgPins;
  *00001111* T0, mspgPins; <RPT MatchPipeline>
  *01010101* T0, mspgPins;
  *10101010* T0, mspgPins; <CENDLOOPA SEQF>
  *11110000* T0, mspgPins;
  *00001111* T0, mspgPins;
  *01010101* T0, mspgPins;
  *10101010* T0, mspgPins;
  *11110000* T0, mspgPins;
  *00001111* T0, mspgPins;
  *01010101* T0, mspgPins;
  *10101010* T0, mspgPins;
  *11110000* T0, mspgPins;
  *00001111* T0, mspgPins;
  *01010101* T0, mspgPins;
  *10101010* T0, mspgPins;
  *11110000* T0, mspgPins;
  *00001111* T0, mspgPins;
  *01010101* T0, mspgPins;
  *XXXXXXXX* T0, mspgPins;
  *11111111* T0, mspgPins;
  *11111111* T0, mspgPins;
  *LLLLLLLL* T0, mspgPins;
  *HHHHHHHH* T0, mspgPins;
  *XXXXXXXX* T0, mspgPins;
  *HLHLHLHL* T0, mspgPins;
  *HHHHLLLL* T0, mspgPins;
  *LLLLHHHH* T0, mspgPins;
  *LHLHLHLH* T0, mspgPins;
  *HLHLHLHL* T0, mspgPins;
  *HHHHLLLL* T0, mspgPins;
  *LLLLHHHH* T0, mspgPins;
  *LHLHLHLH* T0, mspgPins;
  *HLHLHLHL* T0, mspgPins;
  *HHHHLLLL* T0, mspgPins;
  *LLLLHHHH* T0, mspgPins;
  *LHLHLHLH* T0, mspgPins;
  *HLHLHLHL* T0, mspgPins;
  *HHHHLLLL* T0, mspgPins;
  *LLLLHHHH* T0, mspgPins;
  *LHLHLHLH* T0, mspgPins;
  *XXXXXXXX* T0, mspgPins;
  *HHHHHHHH* T0, mspgPins; //<RET>
  *LLLLLLLL* T0, mspgPins; <USEQ_END>
}
