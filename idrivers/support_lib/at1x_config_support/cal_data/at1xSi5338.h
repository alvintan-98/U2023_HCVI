#pragma once

#include <instrument_generic/i2c/I2cBus.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>

////////////////////////////////////////////////////////////////////////////////
class Si5338
{
private:
    bool mDebug;                       // Debug flag. Set by  'setenv  AT1x_ADC_SI5338_DBG'
    int mAddr;                         // Si5338 address
    int mPage;                         // Si5338 register page
    int mResult;
    LTXC::Cosmos::Mutex::Lock* mLock;  // i2c mutex
    LTXC::Core::HWContext& mContext;
    LTXC::Core::I2C_Bus* mBus;
    LTXC::Core::RegisterBus& mRegBus;

    int i2cSetPage(int pageNo);
    int i2cPeek(int regNo);
    int i2cPoke(int regNo, int regVal);
    static std::map<int, unsigned char> masks;

public:
    Si5338(LTXC::Core::RegisterBus& regBus);
    ~Si5338();
    int init();
    int poke(int regNo, int regVal);
};
