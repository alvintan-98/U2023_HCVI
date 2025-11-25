Unison:U1.0:S4.1;

Pattern PatternMultiSitePin {
Type Logic;
PinList = "TrigAux+TrigOut";
PinUsage "TrigAux" = GX;
PinUsage "TrigAux" = D96;
PinUsage "TrigOut" = PD;
AliasMap AliasMapSync_pin;

Default WaveformTable W0;

$Pat1
    *00 XX*; <SELECT 0>
    *00 XX*; <RPT 256>
    *00 XX*;
    *00 XX*; <RPT 19>
    *10 XX*;
    *00 XX*; <RPT 19>
    *00 XX*;
    *00 XX*; <RPT 19>
    *01 XX*;
    *00 XX*; <RPT 19>
    *00 XX*;
    *00 XX*; <RPT 18>
    *00 XX*;
}
