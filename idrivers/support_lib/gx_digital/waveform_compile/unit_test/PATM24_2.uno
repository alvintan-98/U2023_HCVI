Unison:U0.2:S4.3;

Pattern PATM24_2 {
Type USeq;
PinList = "M24Pins";
PinUsage "M24Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable T0;
Default Vector *XXXXXXXXXXXXXXXXXXXXXXXX*;
USeqPins mspgPins = "P016+P017";


$PATM24_2
  *00* T0, mspgPins; <USEQ 250>
  *11* T0, mspgPins; 
  *XX* T0, mspgPins; <CLOOPA 100>
  *10* T0, mspgPins;
  *11* T0, mspgPins;
  *00* T0, mspgPins; <RPT MatchPipeline>
  *01* T0, mspgPins;
  *10* T0, mspgPins; <CENDLOOPA SEQF>
  *11* T0, mspgPins;
  *00* T0, mspgPins;
  *01* T0, mspgPins;
  *10* T0, mspgPins;
  *11* T0, mspgPins;
  *00* T0, mspgPins;
  *01* T0, mspgPins;
  *10* T0, mspgPins;
  *11* T0, mspgPins;
  *00* T0, mspgPins;
  *01* T0, mspgPins;
  *10* T0, mspgPins;
  *11* T0, mspgPins;
  *00* T0, mspgPins;
  *01* T0, mspgPins;
  *XX* T0, mspgPins;
  *11* T0, mspgPins;
  *11* T0, mspgPins;
  *LL* T0, mspgPins;
  *HH* T0, mspgPins;
  *XX* T0, mspgPins;
  *HL* T0, mspgPins;
  *HH* T0, mspgPins;
  *LL* T0, mspgPins;
  *LH* T0, mspgPins;
  *HL* T0, mspgPins;
  *HH* T0, mspgPins;
  *LL* T0, mspgPins;
  *LH* T0, mspgPins;
  *HL* T0, mspgPins;
  *HH* T0, mspgPins;
  *LL* T0, mspgPins;
  *LH* T0, mspgPins;
  *HL* T0, mspgPins;
  *HH* T0, mspgPins;
  *LL* T0, mspgPins;
  *LH* T0, mspgPins;
  *XX* T0, mspgPins;
  *HH* T0, mspgPins; //<RET>
  *LL* T0, mspgPins; <USEQ_END>
}
