Unison:U1.0c:S5.3;
Pattern Pat6_X1 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "FirstPins"; 
PinUsage "FirstPins" = FX;
Default WaveformTable wft1;

SyncRef { SyncRefPat }

$ST_PIN_01 *0 0 0 0*;
           *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *1 1 1 1*;
           *0 0 0 0*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
$SP_PIN_01 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *1 1 1 1*;
           *0 0 0 0*; <RPT 6>
$SP_PIN_02 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *1 1 1 1*;
           *0 0 0 0*; <RPT 6>
$SP_PIN_03 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *1 1 1 1*;
           *0 0 0 0*; <RPT 6>
$SP_PIN_04 *0 0 0 0*;

$ST_PAT_01 *0 0 0 0*;
           *0 0 0 0*; [RESYNC]
           *0 0 0 0*; <RPT 200>
           *0 0 0 0*; [TRIG]
           *0 0 0 0*; <RPT 6> // need additional cycles for non-FX2 instruments for trigger to propagate through pipeline
$SP_PAT_01 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *0 0 0 0*; [TRIG]
           *0 0 0 0*; <RPT 6>
$SP_PAT_02 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *0 0 0 0*; [TRIG]
           *0 0 0 0*; <RPT 6>
$SP_PAT_03 *0 0 0 0*;
           *0 0 0 0*; <RPT 200>
           *0 0 0 0*; [TRIG]
           *0 0 0 0*; <RPT 6>
$SP_PAT_04 *0 0 0 0*;
}
