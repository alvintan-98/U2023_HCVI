Unison:SyntaxRevision1709.1;
Pattern SyncRef_Pattern {
Comment = "";
Type Logic;

PinList = "DigitalPins";
PinUsage "DigitalPins" = FX;
AliasMap LTXC_MSDMap;
Default WaveformTable WT;

SyncRef { SyncRef_Trig_Dig }

$ST_00          *00*;
                *00*;
                *00*; [TRIG] "pattern trigger for dighr"
                *00*; <RPT 1599> 
                *00*; <RPT 3240> "No clocks or triggers for awghr"
                *00*; 
                *00*; 
$SP_00          *00*; <STOP_IDLE>

$ST_01          *00*;
                *00*;
                *00*; [TRIG] "pattern trigger for dighr"
                *00*; <RPT 1599> 
                *01*; <RPT 3240> "NRZ trigger only for awghr"
                *00*; 
                *00*; 
$SP_01          *00*; <STOP_IDLE>

$ST_10          *00*;
                *00*;
                *00*; [TRIG] "pattern trigger for dighr"
                *00*; <RPT 1599> 
                *10*; <RPT 3239> "RZ clock only for awghr"
                *00*; 
                *00*; 
$SP_10          *00*; <STOP_IDLE>

$ST_11_3240clks *00*;
                *00*;
                *00*; [TRIG] "pattern trigger for dighr"
                *00*; <RPT 1599> "measure some zeroes before sending awghr trig"
                *11*; <RPT 3240> "RZ clock and NRZ trigger for awghr"
                *00*; 
                *00*; 
$SP_11_3240clks *00*; <STOP_IDLE>

$ST_11_3241clks *00*;
                *00*;
                *00*; [TRIG] "pattern trigger for dighr"
                *00*; <RPT 1599> "measure some zeroes before sending awghr trig"
                *11*; <RPT 3241> "RZ clock and NRZ trigger for awghr"
                *00*; 
                *00*; 
$SP_11_3241clks *00*; <STOP_IDLE>
}
