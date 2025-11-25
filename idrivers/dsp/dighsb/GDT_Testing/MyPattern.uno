enVision-Unison:"bl8:gwalschl_UTL_126373_Dec01:S4.3";
Pattern MyPattern {
Mode MixedSignal;
AliasMap "DefaultAliasMap"; 
Type Generic;

PinList = "dig1"; 
Default TimeSet MyTimeSet;

SyncRef { MySyncRef }


$StartSingle
*1*;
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
