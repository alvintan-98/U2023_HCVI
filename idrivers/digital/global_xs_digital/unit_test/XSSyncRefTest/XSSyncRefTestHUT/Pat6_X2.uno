Unison:U1.0c:S5.3;
Pattern Pat6_X2 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "FirstPins"; 
PinUsage "FirstPins" = FX;
DataRatio 2 = "FirstPins";
Default WaveformTable wft1;

SyncRef { SyncRefPat }

$ST_PIN_01 *00 00 00 00*;
           *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *10 10 10 10*;
           *00 00 00 00*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
$SP_PIN_01 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *01 01 01 01*;
           *00 00 00 00*; <RPT 6>
$SP_PIN_02 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *10 10 10 10*;
           *00 00 00 00*; <RPT 6>
$SP_PIN_03 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *01 01 01 01*;
           *00 00 00 00*; <RPT 6>
$SP_PIN_04 *00 00 00 00*;

$ST_PAT_01 *00 00 00 00*;
           *00 00 00 00*; [RESYNC]
           *00 00 00 00*; <RPT 200>
           *00 00 00 00*; [TRIG]
           *00 00 00 00*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
$SP_PAT_01 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *00 00 00 00*; [TRIG]
           *00 00 00 00*; <RPT 6>
$SP_PAT_02 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *00 00 00 00*; [TRIG]
           *00 00 00 00*; <RPT 6>
$SP_PAT_03 *00 00 00 00*;
           *00 00 00 00*; <RPT 200>
           *00 00 00 00*; [TRIG]
           *00 00 00 00*; <RPT 6>
$SP_PAT_04 *00 00 00 00*;
}
