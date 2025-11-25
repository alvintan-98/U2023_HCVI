#include "EVm_WriteReg.h"
#include "FXConst.h"
#include "vector"
#include "map"
#include "stdio.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

const int32 TSFS_INSTRUCTION_FAIL = 0x00020000;
const int32 TSFS_FUNCTIONAL_FAIL = 0x00010000;


MSD_ETIC_API MSD_STATUS EVm_FirstFail(const MSD_FIRST_FAIL_MODE failMode)
{
    int32 tssValue;
    switch (failMode) {
    case MSD_FIRST_FAIL_STOP:
        tssValue = EVr_RST_IGN_FAIL_TO_SHUTDOWN;
        break;
    default:
        tssValue = EVr_SET_IGN_FAIL_TO_SHUTDOWN;
    }

    msd_write_int(TSSMODE, tssValue);
    return MSD_OK;
}

