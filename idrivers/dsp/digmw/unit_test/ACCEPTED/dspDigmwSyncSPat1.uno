Unison:U0.2:S4.3;

Pattern dspDigmwSyncPat1 {
Mode Digital;
Type Generic;
Default SignalHeader Hd1;
Default WaveformTable W0;

$Pat1
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*; "dspDigmwSyncSPat1.uno LTX"
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 10>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo10*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 9>
    *ZoSNZoSNZoSNZoSNZoSNZoSNZoSNZo01*;
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 5000>
$EndSA
    *ZZZZZZZZZZZZZZZZZZZZZZZZZZZZZZ00*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx00*;
}
