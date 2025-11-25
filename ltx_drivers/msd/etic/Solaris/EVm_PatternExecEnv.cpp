#include "FXConst.h"
#include "EVm_Include.h"
#include "etic/EVe_BurstWait.hxx"

inline EV_BURST_WAIT_MODE MsdToEvBurstWaitMode(MSD_PATTERN_WAIT_MODE mode)
{
    switch (mode) {
    case MSD_WAIT_STOP: return EV_BURST_WAIT_STOP;
    case MSD_WAIT_KA  : return EV_BURST_WAIT_KA;
    case MSD_WAIT_CONT: return EV_BURST_WAIT_CONT;
    default: return EV_BURST_WAIT;
    }
}

