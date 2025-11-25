Unison:U0.2:S4.3;

Pattern CpmX1Simple {
Type Logic;
PinList = "P00";
PinUsage "P00" = FX;
// AliasMap LTXC_MSDMap;
AliasMap CUS_DigMap; // = "DIGPins";

$start
*C* T0;
*1* T0; <rpt 10>
*0* T0;
*1* T0; 
*0* T0; <LoopA 10>
*1* T0;
*0* T0;
*0* T0;
*0* T0; <EndLoopA>
*0* T0;
*0* T0;
*0* T0;
*0* T0; <LCA 100>
$LoopStart
*0* T0;
*0* T0; <SetFlag (F1)>
*0* T0; 
*0* T0; <COND NZCA>
*0* T0; <CJMP LoopStart, CA-->
*0* T0;
*1* T0;
*1* T0; <rpt 10>
*0* T0;
*C* T0;
$lastVector
*0* T0;
}







