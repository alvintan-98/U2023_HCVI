Unison:SyntaxRevision1709.1;
Pattern SyncRef_Pattern {
Comment = "";
Type Logic;

PinList = "DigitalPins";
PinUsage "DigitalPins" = FX;
AliasMap LTXC_MSDMap;
Default WaveformTable WT;

SyncRef { SyncRef_Trig_Awg }

$ST_00  *00*;
        *00*;
        *00*; [TRIG] "Send trig for awghr"
        *00*; <RPT 4384> 
        *00*; "No clock or trig for dighr"
        *00*; <RPT 10560>
        *00*; 
        *00*; 
$SP_00  *00*; <STOP_IDLE>

$ST_01  *00*;
        *00*;
        *00*; [TRIG] "Send trig for awghr"
        *00*; <RPT 4384> 
        *01*; "Send NRZ trig but no clock for dighr"
        *00*; <RPT 10560>
        *00*; 
        *00*; 
$SP_01  *00*; <STOP_IDLE>

$ST_10  *00*;
        *00*;
        *00*; [TRIG] "Send trig for awghr"
        *00*; <RPT 4384> 
        *10*; "Send RZ clock but no trig for dighr"
        *10*; <RPT 10560>
        *00*; 
        *00*; 
$SP_10  *00*; <STOP_IDLE>

$ST_11  *00*;
        *00*;
        *00*; [TRIG] "Send trig for awghr"
        *00*; <RPT 4384> 
        *11*; "Send RZ clock and NRZ trig for dighr"
        *10*; <RPT 10560>
        *00*; 
        *00*; 
$SP_11  *00*; <STOP_IDLE>
}
