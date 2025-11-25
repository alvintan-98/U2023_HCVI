Unison:U0.2:S4.3;

Pattern DiffInputX1 {
Type Logic;
PinList = "DiffAPins";
PinUsage "DiffAPins" = FX;
AliasMap LTXC_MSDMap;

/*
 FX2Pins16                 FX2Pins32                                           FXHSPins */

$DiffInputX1_Start
*X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X* T0;
*1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L* T0;
*0 1 0 1  L H H L L H H L  0 1 0 1  L H H L L H H L  0 1 0 1  L H H L L H H L  0 1 0 1  L H H L L H H L* T0;
*1 0 1 0  H L L H H L L H  1 0 1 0  H L L H H L L H  1 0 1 0  H L L H H L L H  1 0 1 0  H L L H H L L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*1 0 0 0  H L L H L H L H  1 0 0 0  H L L H L H L H  1 0 0 0  H L L H L H L H  1 0 0 0  H L L H L H L H* T0;
*0 1 0 0  L H H L L H L H  0 1 0 0  L H H L L H L H  0 1 0 0  L H H L L H L H  0 1 0 0  L H H L L H L H* T0;
*0 0 1 0  L H L H H L L H  0 0 1 0  L H L H H L L H  0 0 1 0  L H L H H L L H  0 0 1 0  L H L H H L L H* T0;
*0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L* T0;
*0 0 1 1  L H L H H L H L  0 0 1 1  L H L H H L H L  0 0 1 1  L H L H H L H L  0 0 1 1  L H L H H L H L* T0;
*0 1 1 1  L H H L H L H L  0 1 1 1  L H H L H L H L  0 1 1 1  L H H L H L H L  0 1 1 1  L H H L H L H L* T0;
*1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L* T0;
*1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X* T0;
                                                                                                      
$DiffInputX1_Stop                                                                                   
*0 0 0 0  X X X X X X X X  0 0 0 0  X X X X X X X X  0 0 0 0  X X X X X X X X  0 0 0 0  X X X X X X X X* T0;
                                                                                                      
*1 1 1 1  L H H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L  1 1 1 1  H L H L H L H L* T0;
*0 1 0 1  L H L H L H H L  0 1 0 1  L H H L L H H L  0 1 0 1  L H H L L H H L  0 1 0 1  L H H L L H H L* T0;
*1 0 1 0  H L L H L H L H  1 0 1 0  H L L H H L L H  1 0 1 0  H L L H H L L H  1 0 1 0  H L L H H L L H* T0;
*0 0 0 0  L H L H L H H L  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H* T0;
*1 0 0 0  H L L H L H L H  1 0 0 0  L H L H L H L H  1 0 0 0  H L L H L H L H  1 0 0 0  H L L H L H L H* T0;
*0 1 0 0  L H H L L H L H  0 1 0 0  L H L H L H L H  0 1 0 0  L H H L L H L H  0 1 0 0  L H H L L H L H* T0;
*0 0 1 0  L H L H H L L H  0 0 1 0  L H L H L H L H  0 0 1 0  L H L H H L L H  0 0 1 0  L H L H H L L H* T0;
*0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H L H  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  H L L H L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H H L L H L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H H L L H  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H H L  0 0 0 0  L H L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  H L L H L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H H L L H L H* T0;
*0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H L H L H  0 0 0 0  L H L H H L L H* T0;
*0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H H L  0 0 0 1  L H L H L H L H* T0;
                                                                                                      
$DiffInputX1_StopFail                                                                       
*X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X  X X 0 0  X X X X X X X X* T0;
}
