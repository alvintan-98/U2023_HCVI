Unison:U0.2:S4.3;

Pattern PatternD96_PinTrig_LongName12345678901234567890123456789012345678 {
Type Logic;
PinList = "TwoD96Pins";
PinUsage "TwoD96Pins" = D96;
AliasMap AliasMapSync;
Default WaveformTable W0;

$Pat1
    *00*;
    *00*; <RPT 10>
    *10*;
    *00*; <RPT 9>
    *01*;
    *00*; <RPT 5000>
$EndSA
    *00*; <RPT 10>
$LAST
    *00*;
}
