Unison:U0.2:S4.3;

Pattern DiffOutputX1 {
Type Logic;
PinList = "DiffBPins";
PinUsage "DiffBPins" = FX;
AliasMap LTXC_MSDMap;

/*
FX2Pins16                    FX2Pins32                                               FXHVPins                    FXHSPins */

$DiffOutputX1_Start
*X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X* T0;
*1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H* T0;
*0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H* T0;
*1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L* T0;
*0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L* T0;
*0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L* T0;
*0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H* T0;
*0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H* T0;
*0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H* T0;
*1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H* T0;
*1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
$DiffOutputX1_Stop                                                                                                            
*X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X   X X X X 0 1 0 1   X X X X* T0;
                                                                                                                                         
*0 1 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H* T0;
*0 1 0 1 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H   0 1 1 0 0 1 1 0   L H L H* T0;
*1 0 0 1 0 1 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L   1 0 0 1 1 0 0 1   H L H L* T0;
*0 1 0 1 0 1 1 0   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*1 0 0 1 0 1 0 1   H L L L   0 1 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L   1 0 0 1 0 1 0 1   H L L L* T0;
*0 1 1 0 0 1 0 1   L H L L   0 1 0 1 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L   0 1 1 0 0 1 0 1   L H L L* T0;
*0 1 0 1 1 0 0 1   L L H L   0 1 0 1 0 1 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L   0 1 0 1 1 0 0 1   L L H L* T0;
*0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 0 1   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   1 0 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 1 0 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 1 0 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 1 0   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   1 0 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 1 0 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L   0 1 0 1 1 0 0 1   L L L L   0 1 0 1 0 1 0 1   L L L L* T0;
*0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 1 0   L L L H   0 1 0 1 0 1 0 1   L L L H   0 1 0 1 0 1 1 0   L L L H* T0;
*0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   0 1 0 1 1 0 1 0   L L H H   1 0 0 1 1 0 1 0   L L H H* T0;
*0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 1 0 1 0 1 0   L H H H   0 1 0 1 1 0 1 0   L H H H* T0;
*1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 0 1 1 0   H H H H* T0;
*1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 1 0   H H H H   1 0 1 0 1 0 0 1   H H H H* T0;
$DiffOutputX1_StopFail                                                                                               
*0 1 0 1 0 1 0 1   X X X X   0 1 0 1 0 1 0 1   X X X X   0 1 0 1 0 1 0 1   X X X X   0 1 0 1 0 1 0 1   X X X X   0 1 0 1 0 1 0 1   X X X X* T0;
}
