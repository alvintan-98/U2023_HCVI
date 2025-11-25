Unison:U0.2:S4.3;
__Pattern MyPattern {
__Mode MixedSignal;
__AliasMap "DefaultAliasMap"; 
__Type Generic;

PinList = "dig1"; 
Default __TimeSet MyTimeSet;

SyncRef { MySyncRef }


$StartSingle
*1*; [TRIG]
$EndSingle
*0*; <STOP>
$StartMultiple
*1*; [TRIG]
*0*;
*1*; [TRIG]
*0*;
*1*; [TRIG]
*0*;
*1*; [TRIG]
*0*;
*0*; <STOP>
}
