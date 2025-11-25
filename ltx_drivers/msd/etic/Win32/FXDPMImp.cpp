#include "FXDPM.h"

FXDPM* CreateDPM(FXSys* fxSys)
{
    FXDPM* dpm = new FXDPM(fxSys);
    return dpm;
}

