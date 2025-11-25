Unison:U0.2:S4.3;

Pattern DiffMuxBidirectX1 {
Type Logic;
PinList = "FX2Pins16+FX2Pins32+FXHSPins";
PinUsage "FX2Pins16+FX2Pins32+FXHSPins" = FX;
AliasMap LTXC_MSDMap;

/*
FX2Pins16          FX2Pins32                           FXHSPins */

$DiffMuxBidirectX1_Start
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;

*1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L* T0;
*0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L* T0;
*1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H* T0;
*0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H* T0;
*0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H* T0;
*0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L* T0;
*0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L* T0;
*0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L* T0;
*1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L* T0;
*1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;

*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;

*H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0* T0;
*L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0* T0;
*H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1* T0;
*L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1* T0;
*L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1* T0;
*L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0* T0;
*L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0  L H L H H L H L  0 1 0 1 1 0 1 0* T0;
*L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0  L H H L H L H L  0 1 1 0 1 0 1 0* T0;
*H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0* T0;
*H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;

*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
$DiffMuxBidirectX1_Stop 
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;

*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;

*0 1 1 0 1 0 1 0  H H H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  L L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H L* T0;
*0 1 0 1 0 1 1 0  L L L H L H H L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L L H L L H H L  0 1 1 0 0 1 1 0  L H H L L H H L* T0;
*1 0 0 1 0 1 0 1  H L H H L H L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L H H H L L H  1 0 0 1 1 0 0 1  H L L H H L L H* T0;
*0 1 0 1 0 1 1 0  L H L L L H H L  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L L L H L H  0 1 0 1 0 1 0 1  L H L H L H L H* T0;
*1 0 0 1 0 1 0 1  H L L H H H L H  0 1 0 1 0 1 0 1  L H L H L H L H  1 0 0 1 0 1 0 1  H L L H H H L H  1 0 0 1 0 1 0 1  H L L H L H L H* T0;
*0 1 1 0 0 1 0 1  L H H L L L L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 1 0 0 1 0 1  L H H L L L L H  0 1 1 0 0 1 0 1  L H H L L H L H* T0;
*0 1 0 1 1 0 0 1  L H L H H L H H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 1 0 0 1  L H L H H L H H  0 1 0 1 1 0 0 1  L H L H H L L H* T0;
*0 1 0 1 0 1 1 0  L H L H L H H H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 1 0  L H L H L H H H  0 1 0 1 0 1 1 0  L H L H L H H L* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  H H L H L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  0 1 0 1 0 1 0 1  H H L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L L L H L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 0 1 0 1 0 1  L L L H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H H H L H L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 0 1 0 1  L H H H L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L L L H L H  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 0 1  L H L L L H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H H H L H  0 1 0 1 0 1 0 1  L H L H L H L H  1 0 0 1 0 1 0 1  H L L H H H L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L L L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 1 0 0 1 0 1  L H H L L L L H* T0;
*0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H H H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 1 0 0 1  L H L H H L H H* T0;
*0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H H  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 0 1  L H L H L H L L* T0;

*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;

*L H H L H L H H  0 1 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0  H L H L H L H H  1 0 1 0 1 0 1 0  H L H L H L H L  1 0 1 0 1 0 1 0* T0;
*L H L H L H L L  0 1 0 1 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0  L H H L L H L L  0 1 1 0 0 1 1 0  L H H L L H H L  0 1 1 0 0 1 1 0* T0;
*H L L H L L L H  1 0 0 1 0 1 0 1  H L L H H L L H  1 0 0 1 1 0 0 1  H L L H H H L H  1 0 0 1 1 0 0 1  H L L H H L L H  1 0 0 1 1 0 0 1* T0;
*L H L H H H H L  0 1 0 1 0 1 1 0  L H L H L H L H  0 1 0 1 0 1 0 1  L H L H H H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1* T0;
*H L L L L H L H  1 0 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  H L L L L H L H  1 0 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1* T0;
*L H L L L H L H  0 1 1 0 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L L L H L H  0 1 1 0 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1* T0;
*L L L H H L L H  0 1 0 1 1 0 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L L L H H L L H  0 1 0 1 1 0 0 1  L H L H H L L H  0 1 0 1 1 0 0 1* T0;
*H H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H L H  0 1 0 1 0 1 0 1  H H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L L  0 1 0 1 0 1 0 1  H L L H L H L H  1 0 0 1 0 1 0 1  L H L H L H L L  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L H H H  0 1 0 1 0 1 0 1  L H H L L H L H  0 1 1 0 0 1 0 1  L H L H L H H H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H L L L H  0 1 0 1 0 1 0 1  L H L H H L L H  0 1 0 1 1 0 0 1  L H L H L L L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L H H H L H  0 1 0 1 0 1 0 1  L H L H L H H L  0 1 0 1 0 1 1 0  L H L H H H L H  0 1 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H L L L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  H L L L L H L H  1 0 0 1 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L H H H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L H L L L H L H  0 1 1 0 0 1 0 1* T0;
*L H L H L H L H  0 1 0 1 0 1 0 1  L L L H L H L H  0 1 0 1 0 1 0 1  L H L H L H L H  0 1 0 1 0 1 0 1  L L L H H L L H  0 1 0 1 1 0 0 1* T0;
*L H L H L H H L  0 1 0 1 0 1 1 0  H H L H L H H L  0 1 0 1 0 1 1 0  L H L H L H H L  0 1 0 1 0 1 1 0  H H L H L H L H  0 1 0 1 0 1 0 1* T0;

*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
$DiffMuxBidirectX1_StopFail
*X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X  X X X X X X X X* T0;
}
