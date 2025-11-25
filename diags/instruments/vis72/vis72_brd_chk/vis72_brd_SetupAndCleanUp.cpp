#include "vis72_brd_SetupAndCleanUp.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

using namespace LTXC;

LTXC::DCVAPI::DiagStatus vis72_brd_Setup::RunTask()
{
    // load default cal factors to hardware
    VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid())));
    // call a full initialize to set the system in a known safe state
    FullInitialize();

    return DCVAPI::DIAGSTATUS_PASS;
}

LTXC::DCVAPI::DiagStatus vis72_brd_CleanUp::RunTask()
{
    // load calibrated cal factors to hardware
    VIS72_VI_CAL_SUPPORT::WriteCalToHW(UTL_GetInternalPinML(UTL_GetPinMLFromPgid(DCVTaskPins().GetPgid())));
    // call a full initialize to leave the system in a known safe state
    FullInitialize();

    VI.SetTimeout(1.0);

    return DCVAPI::DIAGSTATUS_PASS;
}
