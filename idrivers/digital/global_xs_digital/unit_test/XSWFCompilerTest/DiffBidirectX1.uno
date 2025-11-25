Unison:U0.2:S4.3;

Pattern DiffBidirectX1 {
Type Logic;
PinList = "DiffCPins";
PinUsage "DiffCPins" = FX;
AliasMap LTXC_MSDMap;

/*
FX2Pins16          FX2Pins32                           FXHSPins */

$DiffBidirectX1_Start
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H* T0;
*0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H* T0;
*1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*1 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0  H L L L* T0;
*0 1 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0  L H L L* T0;
*0 0 1 0  L L H L  0 0 1 0  L L H L  0 0 1 0  L L H L  0 0 1 0  L L H L* T0;
*0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H* T0;
*0 0 1 1  L L H H  0 0 1 1  L L H H  0 0 1 1  L L H H  0 0 1 1  L L H H* T0;
*0 1 1 1  L H H H  0 1 1 1  L H H H  0 1 1 1  L H H H  0 1 1 1  L H H H* T0;
*1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H* T0;
*1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1* T0;
*L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1* T0;
*H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*H L L L  1 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0* T0;
*L H L L  0 1 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0* T0;
*L L H L  0 0 1 0  L L H L  0 0 1 0  L L H L  0 0 1 0  L L H L  0 0 1 0* T0;
*L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1* T0;
*L L H H  0 0 1 1  L L H H  0 0 1 1  L L H H  0 0 1 1  L L H H  0 0 1 1* T0;
*L H H H  0 1 1 1  L H H H  0 1 1 1  L H H H  0 1 1 1  L H H H  0 1 1 1* T0;
*H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1* T0;
*H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
$DiffBidirectX1_Stop                                   
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;

*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H* T0;
*0 0 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H* T0;
*1 0 0 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L* T0;
*0 0 0 1  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*1 0 0 0  H L L L  0 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0  H L L L* T0;
*0 1 0 0  L H L L  0 0 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0  L H L L* T0;
*0 0 1 0  L L H L  0 0 0 0  L L H L  0 0 1 0  L L H L  0 0 1 0  L L H L* T0;
*0 0 0 1  L L L H  0 0 0 0  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  1 0 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 1 0 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 1 0  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 1  L L L L  0 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  1 0 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 1 0 0  L L L L* T0;
*0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 1 0  L L L L* T0;
*0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 0  L L L H* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;
*H H H H  0 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1  H H H H  1 1 1 1* T0;
*L H L H  0 0 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1  L H L H  0 1 0 1* T0;
*H L H L  1 0 0 0  H L H L  1 0 1 0  H L H L  1 0 1 0  H L H L  1 0 1 0* T0;
*L L L L  0 0 0 1  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0* T0;
*H L L L  1 0 0 0  H L L L  0 0 0 0  H L L L  1 0 0 0  H L L L  1 0 0 0* T0;
*L H L L  0 1 0 0  L H L L  0 0 0 0  L H L L  0 1 0 0  L H L L  0 1 0 0* T0;
*L L H L  0 0 1 0  L L H L  0 0 0 0  L L H L  0 0 1 0  L L H L  0 0 1 0* T0;
*L L L H  0 0 0 1  L L L H  0 0 0 0  L L L H  0 0 0 1  L L L H  0 0 0 1* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  1 0 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 1 0 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 1 0  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 1  L L L L  0 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  1 0 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 1 0 0* T0;
*L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 0 0  L L L L  0 0 1 0* T0;
*L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 1  L L L H  0 0 0 0* T0;
$DiffBidirectX1_StopFail                 
*X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X  X X X X* T0;

}
