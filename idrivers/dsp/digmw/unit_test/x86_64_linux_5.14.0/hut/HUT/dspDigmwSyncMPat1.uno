Unison:U1.0c:S5.3;

Pattern dspDigmwSyncMPat1 {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

$Pat1
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*; "dspDigmwSyncMPat1.uno LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 10>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo10*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 9>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo01*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 5000>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*;
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*;
}
