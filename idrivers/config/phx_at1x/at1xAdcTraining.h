#pragma once

#include "testerbus/hwaccess/HWContext.h"

////////////////////////////////////////////////////////////////////////////////
class WFMS_ADC
{
private:
    LTXC::Core::Register& mReg;
    int mBank;
    bool mDebug;
public:
    WFMS_ADC(LTXC::Core::Register& reg, int bank);

    int reset();
    void reduceLvdsSwing();
    int readAdcClkAlign();
    void clkDlyInc();
    int clkDlyIncDone();
    void clkDlyDec();
    int clkDlyDecDone();
    int clockAllign();

    int readAdcFrameAlign();
    void incFrameClkDly();
    int frameDlyIncDone();
    int frameAllign();
    void dprintf(const char* format, ...);
    int train();
};
