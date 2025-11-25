Unison:SyntaxRevision1909.22;
Pattern DefSubsetPins_SyncRef_Pat {
Comment = "";

Type Logic;
PinList = "AllPins2";
Default SubsetPins = "AllIns2";
PinUsage "AllPins2" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX*;

SyncRef {Sync1, Sync2}

$first_vector_label
*X0000000*;              "vector 1"
*X0000001*; [TRIG,     ] "vector 2"
*X0000011*; [    , TRIG] "vector 3"
*X0000111*; [TRIG, TRIG] "vector 4"
}

